/****************************************************************************
**
** SPDX-License-Identifier: BSD-2-Clause-Patent
**
** SPDX-FileCopyrightText: Copyright (c) 2022 SoftAtHome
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

#include "test-setup.h"
#include "dummy.h"
#include <stdlib.h>
#include <stdio.h>
#include <setjmp.h>
#include <stdarg.h>
#include <cmocka.h>

#include <amxut/amxut_bus.h>
#include <amxut/amxut_dm.h>
#include "mock_gmap.h"
#include "mock_netmodel.h"

#include <debug/sahtrace.h>

#include <yajl/yajl_gen.h>

#include <amxc/amxc.h>
#include <amxp/amxp.h>
#include <amxj/amxj_variant.h>

#include <amxd/amxd_types.h>
#include <amxo/amxo.h>

#include <amxb/amxb.h>
#include <amxc/amxc_macros.h>

#include <gmap/gmap.h>
#include <gmap/gmap_devices_flags.h>

#define DUMMY_TEST_ODL "../common/dummy.odl"


int test_setup(void** state) {
    amxut_bus_setup(state);

    amxut_dm_load_odl(DUMMY_TEST_ODL);

    mock_gmap_clear();

    _dummy_main(0, amxut_bus_dm(), amxut_bus_parser());

    amxut_bus_handle_events();

    return 0;
}

int test_teardown(void** state) {
    _dummy_main(1, amxut_bus_dm(), amxut_bus_parser());

    amxut_bus_handle_events();
    amxut_bus_teardown(state);

    mock_gmap_clear();

    return 0;
}

gmap_self_selfdev_t* test_setup_create_selfdev(void) {
    gmap_self_selfdev_t* selfdev = NULL;
    bool ok = false;

    mock_gmap_expect_createDevice("superDuperHGW", "gmap-self", "self protected physical hgw", true, NULL, true);
    mock_gmap_expect_setActive("superDuperHGW", true, true);
    ok = gmap_self_selfdev_new(&selfdev, "superDuperHGW", GMAP_SELF_SELFDEV_DEVTYPE_HGW);
    assert_true(ok);
    assert_non_null(selfdev);
    return selfdev;
}
