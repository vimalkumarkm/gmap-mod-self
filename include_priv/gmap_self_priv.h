/****************************************************************************
**
** Copyright (c) 2021 SoftAtHome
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
#if !defined(__GMAP_SELF_PRIV_H__)
#define __GMAP_SELF_PRIV_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#include <yajl/yajl_gen.h>

#include <amxc/amxc.h>
#include <amxp/amxp.h>
#include <amxj/amxj_variant.h>

#include <amxd/amxd_types.h>
#include <amxo/amxo.h>

#include <amxb/amxb.h>

#include <gmap/gmap.h>
#include <gmap/gmap_devices_flags.h>

#define GMAP_SELF_UNUSED __attribute__((unused))
#define GMAP_SELF_PRIVATE __attribute__ ((visibility("hidden")))

int _gmap_self_main_sop(int reason, amxd_dm_t* dm, amxo_parser_t* parser);

// gmap-self private functions
bool GMAP_SELF_PRIVATE gmap_self_create_hgw(const char* hgw_name);
bool GMAP_SELF_PRIVATE gmap_self_create_devices(void);
bool GMAP_SELF_PRIVATE gmap_self_link_devices(const char* hgw_name);
bool GMAP_SELF_PRIVATE gmap_self_update_hgw(const char* hgw_name);
bool GMAP_SELF_PRIVATE gmap_self_update_bridge(const char* dev_name, amxc_var_t* dev_value);
bool GMAP_SELF_PRIVATE gmap_self_update_wless_device(const char* dev_name, amxc_var_t* dev_value);
bool GMAP_SELF_PRIVATE gmap_self_update_wired_device(const char* dev_name, amxc_var_t* dev_value);

// bus calls to other components
amxc_var_t* gmap_self_read_json_from_file(const char* fname);
amxc_var_t* gmap_self_call_network_device_status(void);
amxc_var_t* gmap_self_call_deviceinfo_get(void);

amxo_parser_t* gmap_self_get_parser(void);
amxb_bus_ctx_t* gmap_self_get_ctx(void);
amxc_var_t* gmap_self_get_config(void);

#define when_failed(x, l, c) if((x) != 0) { c; goto l; }

#ifdef __cplusplus
}
#endif

#endif // __GMAP_SELF_PRIV_H__
