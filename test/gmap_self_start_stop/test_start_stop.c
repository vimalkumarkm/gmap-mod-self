/****************************************************************************
**
** Copyright (c) 2020 SoftAtHome
**
** Redistribution and use in source and binary forms, with or
** without modification, are permitted provided that the following
** conditions are met:
**
** 1. Redistributions of source code must retain the above copyright
** notice, this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above
** copyright notice, this list of conditions and the following
** disclaimer in the documentation and/or other materials provided
** with the distribution.
**
** Subject to the terms and conditions of this license, each
** copyright holder and contributor hereby grants to those receiving
** rights under this license a perpetual, worldwide, non-exclusive,
** no-charge, royalty-free, irrevocable (except for failure to
** satisfy the conditions of this license) patent license to make,
** have made, use, offer to sell, sell, import, and otherwise
** transfer this software, where such license applies only to those
** patent claims, already acquired or hereafter acquired, licensable
** by such copyright holder or contributor that are necessarily
** infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright
** holders and non-copyrightable additions of contributors, in
** source or binary form) alone; or
**
** (b) combination of their Contribution(s) with the work of
** authorship to which such Contribution(s) was added by such
** copyright holder or contributor, if, at the time the Contribution
** is added, such addition causes such combination to be necessarily
** infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any
** copyright holder or contributor is granted under this license,
** whether expressly, by implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
** CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
** INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
** MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
** CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
** USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
** AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
** ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
** POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/
#include <stdlib.h>
#include <stdio.h>
#include <setjmp.h>
#include <stdarg.h>
#include <cmocka.h>

#include "../common/mock.h"

#include "gmap_self_priv.h"
#include "test_start_stop.h"

static amxd_dm_t dm;
static amxo_parser_t parser;
static amxb_bus_ctx_t* bus_ctx = NULL;
static amxb_bus_ctx_t* alternative_bus_ctx = NULL;

#define DUMMY_TEST_ODL "../common/dummy.odl"

amxb_bus_ctx_t* __wrap_amxb_be_who_has(UNUSED const char* object_path);

static void handle_events(void) {
    printf("Handling events ");
    while(amxp_signal_read() == 0) {
        printf(".");
    }
    printf("\n");
}

amxb_bus_ctx_t* __wrap_amxb_be_who_has(UNUSED const char* object_path) {
    mock();
    return bus_ctx == NULL ? alternative_bus_ctx : bus_ctx;
}

int test_setup(UNUSED void** state) {
    amxd_object_t* root_obj = NULL;
    int retval = 0;

    assert_int_equal(amxd_dm_init(&dm), amxd_status_ok);
    assert_int_equal(amxo_parser_init(&parser), 0);

    assert_int_equal(test_register_dummy_be(), 0);

    amxo_resolver_ftab_add(&parser, "status", AMXO_FUNC(dummy_function));
    amxo_resolver_ftab_add(&parser, "_get", AMXO_FUNC(dummy_function));

    root_obj = amxd_dm_get_root(&dm);
    assert_non_null(root_obj);

    retval = amxo_parser_parse_file(&parser, DUMMY_TEST_ODL, root_obj);
    printf("PARSER MESSAGE = %s\n", amxc_string_get(&parser.msg, 0));
    assert_int_equal(retval, 0);

    amxp_sigmngr_add_signal(NULL, "connection-added");
    amxp_sigmngr_add_signal(NULL, "listen-added");
    amxp_sigmngr_add_signal(NULL, "connection-deleted");

    // Create dummy/fake bus connections
    assert_int_equal(amxb_connect(&bus_ctx, "dummy:/tmp/dummy.sock"), 0);
    amxo_connection_add(&parser, amxb_get_fd(bus_ctx), connection_read, "dummy:/tmp/dummy.sock", AMXO_BUS, bus_ctx);
    assert_int_equal(amxb_connect(&alternative_bus_ctx, "dummy:/tmp/dummy.sock"), 0);
    amxo_connection_add(&parser, amxb_get_fd(alternative_bus_ctx), connection_read, "dummy:/tmp/other.sock", AMXO_BUS, alternative_bus_ctx);
    // Register data model
    amxb_register(bus_ctx, &dm);
    amxb_register(alternative_bus_ctx, &dm);

    _dummy_main(0, &dm, &parser);

    handle_events();

    return 0;
}

int test_teardown(UNUSED void** state) {
    _dummy_main(1, &dm, &parser);

    amxo_parser_clean(&parser);
    amxd_dm_clean(&dm);

    test_unregister_dummy_be();

    return 0;
}

void test_can_start_plugin(UNUSED void** state) {
    dummy_set_file(NET_DEV_STATUS, "../common/data/network_devices_empty.json");

    expect_string(__wrap_gmap_devices_createDevice, key, "HGW");
    expect_string(__wrap_gmap_devices_createDevice, discovery_source, "gmap-self");
    expect_string(__wrap_gmap_devices_createDevice, tags, "self physical");
    will_return(__wrap_gmap_devices_createDevice, true);
    // check if amxb_who_has is called
    will_return(__wrap_amxb_be_who_has, 0);

    assert_int_equal(_gmap_self_main_sop(0, &dm, &parser), 0);

    assert_non_null(gmap_self_get_parser());
    assert_ptr_equal(gmap_self_get_parser(), &parser);

    assert_non_null(gmap_self_get_config());
    assert_ptr_equal(gmap_self_get_config(), &parser.config);

    assert_non_null(gmap_self_get_ctx());
    assert_ptr_equal(gmap_self_get_ctx(), bus_ctx);
}

void test_can_stop_plugin(UNUSED void** state) {
    // check if amxb_who_has is called
    assert_int_equal(_gmap_self_main_sop(1, &dm, &parser), 0);
}

void test_start_fails_when_create_device_fails(UNUSED void** state) {
    dummy_set_file(NET_DEV_STATUS, "../common/data/network_devices_empty.json");

    expect_string(__wrap_gmap_devices_createDevice, key, "HGW");
    expect_string(__wrap_gmap_devices_createDevice, discovery_source, "gmap-self");
    expect_string(__wrap_gmap_devices_createDevice, tags, "self physical");
    will_return(__wrap_gmap_devices_createDevice, false);

    // check if amxb_who_has is called
    will_return(__wrap_amxb_be_who_has, 0);
    assert_int_not_equal(_gmap_self_main_sop(0, &dm, &parser), 0);
}

void test_hgw_name_is_taken_from_config_option(UNUSED void** state) {
    dummy_set_file(NET_DEV_STATUS, "../common/data/network_devices_empty.json");
    amxc_var_add_key(cstring_t, &parser.config, "hgw-name", "TEST-HGW-NAME");

    expect_string(__wrap_gmap_devices_createDevice, key, "TEST-HGW-NAME");
    expect_string(__wrap_gmap_devices_createDevice, discovery_source, "gmap-self");
    expect_string(__wrap_gmap_devices_createDevice, tags, "self physical");
    will_return(__wrap_gmap_devices_createDevice, true);
    // check if amxb_who_has is called
    will_return(__wrap_amxb_be_who_has, 0);

    assert_int_equal(_gmap_self_main_sop(0, &dm, &parser), 0);
    assert_int_equal(_gmap_self_main_sop(1, &dm, &parser), 0);
}

void test_entry_point_ignores_unhandled_reasons(UNUSED void** state) {
    assert_int_equal(_gmap_self_main_sop(99, &dm, &parser), 0);
}

void test_can_switch_to_other_connection_when_active_is_closed(UNUSED void** state) {
    expect_string(__wrap_gmap_devices_createDevice, key, "TEST-HGW-NAME");
    expect_string(__wrap_gmap_devices_createDevice, discovery_source, "gmap-self");
    expect_string(__wrap_gmap_devices_createDevice, tags, "self physical");
    will_return(__wrap_gmap_devices_createDevice, true);

    // check if amxb_who_has is called
    will_return(__wrap_amxb_be_who_has, 0);
    assert_int_equal(_gmap_self_main_sop(0, &dm, &parser), 0);

    // check if amxb_who_has is called
    will_return(__wrap_amxb_be_who_has, 0);
    amxo_connection_remove(&parser, amxb_get_fd(bus_ctx));

    amxb_disconnect(bus_ctx);
    amxb_free(&bus_ctx);
}

void test_fails_to_start_when_no_devices_object_found(UNUSED void** state) {
    amxb_disconnect(alternative_bus_ctx);
    amxb_free(&alternative_bus_ctx);

    // check if amxb_who_has is called
    will_return(__wrap_amxb_be_who_has, 0);
    assert_int_not_equal(_gmap_self_main_sop(0, &dm, &parser), 0);
}
