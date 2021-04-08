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

#define SAHTRACES_LEVEL 500

#include <stdio.h>
#include <debug/sahtrace.h>

#include "gmap_self_priv.h"

#define ME "gmap-self-main"
typedef struct _gmap_self {
    amxo_parser_t* parser;          // the odl parser
    amxb_bus_ctx_t* ctx;            // bus context
    const char* hgw_name;           // the hgw name
} gmap_self_t;

static gmap_self_t gmap_self;

static void gmap_self_on_delete_fd(GMAP_SELF_UNUSED const char* const sig_name,
                                   const amxc_var_t* const data,
                                   GMAP_SELF_UNUSED void* const priv) {
    int fd = -1;
    if(amxc_var_type_of(data) != AMXC_VAR_ID_FD) {
        goto leave;
    }

    fd = amxc_var_dyncast(fd_t, data);
    if(fd != amxb_get_fd(gmap_self.ctx)) {
        goto leave;
    }

    SAH_TRACEZ_WARNING(ME, "Current active connection is closed");
    gmap_self.ctx = amxb_be_who_has("Devices.Device");
    gmap_client_init(gmap_self.ctx); // reset gmap client connection
    if(gmap_self.ctx == NULL) {
        SAH_TRACEZ_ERROR(ME, "No connection can provide 'Devices.Device'");

    } else {
        amxo_connection_t* con = amxo_connection_get(gmap_self.parser,
                                                     amxb_get_fd(gmap_self.ctx));
        (void) con; // to avoid warning when SAH_TRACE macros are disabled
        SAH_TRACEZ_INFO(ME, "Switched to connection uri = %s", con->uri);
    }

leave:
    return;
}

static int gmap_self_init(GMAP_SELF_UNUSED amxd_dm_t* dm,
                          amxo_parser_t* parser) {
    SAH_TRACEZ_IN(ME);
    bool success = true;
    int retval = 0;
    amxc_var_t* config = &parser->config;
    amxo_connection_t* con = NULL;
    (void) con; // to avoid warning when SAH_TRACE macros are disabled

    gmap_self.parser = parser;

    // if hgw-name is not set in gmap-self.odl, use HGW as name
    gmap_self.hgw_name = GETP_CHAR(config, "hgw-name");
    if(gmap_self.hgw_name == NULL) {
        gmap_self.hgw_name = "HGW";
    }

    // reuse bus context of 'parser'
    // Why is this ok?
    //    -> amxrt will never close the connection by itself, it guarantees
    //       that the connection is valid during the lifetime of the application
    //       unless the application closes it (this code)
    //
    // However it is possible that the remote side closes the connection, in
    // that case amxrt will make sure that a "connection-deleted" signal is
    // send, which can be handled in this application.
    //
    // if needed you can add an slot (= ambiorix signal callback) that handles
    // the ambiorix signal
    amxp_slot_connect(NULL, "connection-deleted", NULL, gmap_self_on_delete_fd, NULL);

    gmap_self.ctx = amxb_be_who_has("Devices.Device");
    if(gmap_self.ctx == NULL) {
        SAH_TRACEZ_ERROR(ME, "gMap data model not found 'Devices.Device'");
        SAH_TRACEZ_ERROR(ME, "is gmap-server running?");
        retval = -1;
        goto leave;
    }

    con = amxo_connection_get(parser, amxb_get_fd(gmap_self.ctx));
    SAH_TRACEZ_INFO(ME, "Connection uri = %s", con->uri);

    gmap_client_init(gmap_self.ctx);

    success = gmap_self_create_hgw(gmap_self.hgw_name) &&
        gmap_self_create_devices() &&
        gmap_self_link_devices(gmap_self.hgw_name);

    if(success == false) {
        SAH_TRACEZ_ERROR(ME, "Could not initialize gMap-self");
        retval = -1;
    }

leave:
    SAH_TRACEZ_OUT(ME);
    return retval;
}

static void gmap_self_cleanup(void) {
    SAH_TRACEZ_IN(ME);
    SAH_TRACEZ_OUT(ME);
}

amxo_parser_t* gmap_self_get_parser(void) {
    return gmap_self.parser;
}

amxc_var_t* gmap_self_get_config(void) {
    return &(gmap_self.parser->config);
}

amxb_bus_ctx_t* gmap_self_get_ctx(void) {
    return gmap_self.ctx;
}

int _gmap_self_main_sop(int reason,
                        amxd_dm_t* dm,
                        amxo_parser_t* parser) {
    int retval = 0;
    switch(reason) {
    case 0: // AMXO_START
        retval = gmap_self_init(dm, parser);
        break;

    case 1: // AMXO_STOP
        gmap_self_cleanup();
        break;

    default:
        // not handled reason - should not fail
        break;
    }

    return retval;
}



