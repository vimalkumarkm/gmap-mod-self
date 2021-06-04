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
#include <stdlib.h>
#include <stdio.h>
#include <debug/sahtrace.h>

#include "gmap_self_priv.h"

#define ME "gmap-self"

static void gmap_self_link_intf(const char* name, const amxc_llist_t* lmembers) {
    bool ret = false;

    amxc_llist_for_each(it, lmembers) {
        const char* llname = amxc_var_constcast(cstring_t, amxc_var_from_llist_it(it));
        SAH_TRACEZ_INFO(ME, "Linking=[%s] with=[%s]", name, llname);

        if((ret = gmap_devices_setLink(name, llname, "default"))) {
            SAH_TRACEZ_INFO(ME, "Successfully linked");
        } else {
            SAH_TRACEZ_ERROR(ME, "Failed to link! ret = %d", ret);
        }
    }
}

bool gmap_self_update_bridge(const char* dev_name, amxc_var_t* dev_value) {
    bool success = true;

    SAH_TRACEZ_INFO(ME, "Setting bridge's parameters in gMap");
    const char* dev_macaddr = GET_CHAR(dev_value, "macaddr");
    const bool dev_up = GET_BOOL(dev_value, "up");

    amxc_var_t bridge_params;
    amxc_var_init(&bridge_params);
    amxc_var_set_type(&bridge_params, AMXC_VAR_ID_HTABLE);

    amxc_var_add_key(cstring_t, &bridge_params, "PhysAddress", dev_macaddr);
    amxc_var_add_key(bool, &bridge_params, "Active", dev_up);

    if(gmap_device_set(dev_name, &bridge_params) == true) {
        SAH_TRACEZ_INFO(ME, "gMap_device_set was successful");
    } else {
        SAH_TRACEZ_ERROR(ME, "gMap_device_set failed");
        success = false;
    }

    amxc_var_clean(&bridge_params);
    return success;
}

bool gmap_self_update_wired_device(const char* dev_name, amxc_var_t* dev_value) {
    bool success = true;

    SAH_TRACEZ_INFO(ME, "Setting wired device's parameters in gMap");

    const int64_t dev_speed = atoi(GET_CHAR(dev_value, "speed"));
    const char* dev_macaddr = GET_CHAR(dev_value, "macaddr");
    const bool dev_up = GET_BOOL(dev_value, "up");

    // get the highest supported link speed, this is the last element of 'link-supported' list
    amxc_var_t* dev_link_supported = GET_ARG(dev_value, "link-supported");
    size_t size = amxc_llist_size(amxc_var_get_const_amxc_llist_t(dev_link_supported));
    const int64_t dev_highest_link_supported = amxc_var_dyncast(int64_t, GETI_ARG(dev_link_supported, size - 1));

    amxc_var_t params;
    amxc_var_init(&params);
    amxc_var_set_type(&params, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(int64_t, &params, "CurrentBitRate", dev_speed);
    amxc_var_add_key(int64_t, &params, "MaxBitRateSupported", dev_highest_link_supported);
    amxc_var_add_key(cstring_t, &params, "PhysAddress", dev_macaddr);
    amxc_var_add_key(bool, &params, "Active", dev_up);

    if(gmap_device_set(dev_name, &params) == true) {
        SAH_TRACEZ_INFO(ME, "gmap_device_set was successful");
    } else {
        SAH_TRACEZ_ERROR(ME, "gmap_device_set failed");
        success = false;
    }
    amxc_var_clean(&params);
    return success;
}

bool gmap_self_update_wless_device(const char* dev_name, amxc_var_t* dev_value) {
    bool success = true;

    SAH_TRACEZ_INFO(ME, "Setting wireless device's parameters in gmap");

    const char* dev_macaddr = GET_CHAR(dev_value, "macaddr");
    const bool dev_up = GET_BOOL(dev_value, "up");

    amxc_var_t params;
    amxc_var_init(&params);
    amxc_var_set_type(&params, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &params, "PhysAddress", dev_macaddr);
    amxc_var_add_key(bool, &params, "Active", dev_up);

    if(gmap_device_set(dev_name, &params) == true) {
        SAH_TRACEZ_INFO(ME, "gmap_device_set was successful");
    } else {
        SAH_TRACEZ_ERROR(ME, "gmap_device_set failed");
        success = false;
    }
    amxc_var_clean(&params);
    return success;
}

static bool gmap_self_create_bridge(const char* dev_name, amxc_var_t* dev_value) {
    SAH_TRACEZ_INFO(ME, "creating 'bridge' device in gmap");
    if(!gmap_devices_createDevice(dev_name, "gmap-self", "self lan mac nemo interface", false, NULL)) {
        SAH_TRACEZ_ERROR(ME, "failed to create device in gMap");
        return false;
    }
    // set attributes related to this bridge device to gMap
    if(!gmap_self_update_bridge(dev_name, dev_value)) {
        SAH_TRACEZ_ERROR(ME, "failed to set bridge attributes to gMap");
        return false;
    }

    return true;
}

static bool gmap_self_create_network_device(const char* dev_name, amxc_var_t* dev_value) {
    amxc_var_t* link_supported = NULL;
    SAH_TRACEZ_INFO(ME, "creating 'Network device' device in gmap");
    if(!gmap_devices_createDevice(dev_name, "gmap-self", "self lan mac eth nemo interface", false, NULL)) {
        SAH_TRACEZ_ERROR(ME, "failed to create device in gMap");
        return false;
    }
    // set attributes related to this 'Network device' device to gMap
    link_supported = GET_ARG(dev_value, "link-supported");
    if(link_supported == NULL) {
        // assume wireless device
        SAH_TRACEZ_INFO(ME, "Setting 'wireless-device' params in gmap");
        if(!gmap_self_update_wless_device(dev_name, dev_value)) {
            SAH_TRACEZ_ERROR(ME, "failed to set wireless-device attributes to gMap");
            return false;
        }
    } else {
        // assume wired device
        SAH_TRACEZ_INFO(ME, "Setting 'wired-device' params in gmap");
        if(!gmap_self_update_wired_device(dev_name, dev_value)) {
            SAH_TRACEZ_ERROR(ME, "failed to set wired-device attributes to gMap");
            return false;
        }
    }

    return true;
}

static bool gmap_self_register_device(const char* dev_name, amxc_var_t* dev_value) {
    const char* type = NULL;

    if(!dev_name || !(*dev_name) || !dev_value) {
        SAH_TRACEZ_ERROR(ME, "Invalid input arguments");
        return false;
    }

    SAH_TRACEZ_INFO(ME, "registering device '%s' to gMap", dev_name);

    type = GET_CHAR(dev_value, "type");
    if(type == NULL) {
        SAH_TRACEZ_ERROR(ME, "No device type found.");
        return false;
    }

    if(strcmp(type, "bridge") == 0) {
        if(!gmap_self_create_bridge(dev_name, dev_value)) {
            return false;
        }
    } else if(strcmp(type, "Network device") == 0) {
        if(!gmap_self_create_network_device(dev_name, dev_value)) {
            return false;
        }
    } else { // default
        // complain but continue
        SAH_TRACEZ_WARNING(ME, "Unknown device type '%s', skipping.", type);
    }

    return true;
}

bool gmap_self_create_devices(void) {
    // For every device found in netifd, create an entry in gMap-server
    bool success = true;
    const amxc_htable_t* table = NULL;

    // get devices from netifd
    amxc_var_t* data = gmap_self_call_network_device_status();
    if(!data) {
        SAH_TRACEZ_ERROR(ME, "no answer received from 'network.device status' call");
        success = false;
        goto exit;
    }

    table = amxc_var_constcast(amxc_htable_t, data);

    // Register each device with gMap-server using the appropriate tags
    amxc_htable_for_each(hit, table) {
        const char* dev_name = amxc_htable_it_get_key(hit);
        amxc_var_t* dev_value = amxc_var_from_htable_it(hit);
        if(!gmap_self_register_device(dev_name, dev_value)) {
            SAH_TRACEZ_ERROR(ME, "Failed to register device");
            success = false;
            break;
        }
    }

exit:
    amxc_var_delete(&data);
    return success;
}

bool gmap_self_link_devices(const char* hgw_name) {
    bool success = true;

    // get devices from netifd
    amxc_var_t* data = gmap_self_call_network_device_status();
    const amxc_htable_t* table = amxc_var_constcast(amxc_htable_t, data);

    // Link udev - ldev
    amxc_htable_for_each(hit, table) {
        const char* dev_name = amxc_htable_it_get_key(hit);
        amxc_var_t* dev_value = amxc_var_from_htable_it(hit);
        SAH_TRACEZ_INFO(ME, "device name=%s", dev_name);

        const char* type = GET_CHAR(dev_value, "type");
        if(type == NULL) {
            SAH_TRACEZ_WARNING(ME, "No device type found.");
            success = false;
            break;
        }

        if(strcmp(type, "bridge") == 0) {
            SAH_TRACEZ_INFO(ME, "processing 'bridge'");
            amxc_var_t* members = GET_ARG(dev_value, "bridge-members");

            if(members == NULL) {
                SAH_TRACEZ_INFO(ME, "No 'bridge-members' found\n");
                amxc_var_delete(&dev_value);
            } else {
                const amxc_llist_t* lmembers = amxc_var_constcast(amxc_llist_t, members);

                // link bridge members to bridge
                gmap_self_link_intf(dev_name, lmembers);

                // link bridge to HGW
                if(gmap_devices_setLink(hgw_name, dev_name, "default")) {
                    SAH_TRACEZ_INFO(ME, "Successfully linked bridge to HGW");
                } else {
                    SAH_TRACEZ_ERROR(ME, "Failed to link bridge to HGW !");
                    success = false;
                    break;
                }
                amxc_var_delete(&members);
            }
        } else if(strcmp(type, "Network device") == 0) {
            SAH_TRACEZ_INFO(ME, "processing 'Network device'");
        } else { // default
            // complain but continue
            SAH_TRACEZ_WARNING(ME, "Unknown device type '%s', skipping.", type);
        }
    }

    amxc_var_delete(&data);
    return success;
}

bool gmap_self_update_hgw(const char* hgw_name) {
    // Update parameters of the HGW. The HGW must be already registered to the gMap
    SAH_TRACEZ_IN(ME);
    bool success = true;
    const char* model = NULL;
    amxc_var_t* deviceInfo_data = NULL;
    const char* description = NULL;
    const char* version = NULL;
    amxc_var_t hgw_params;

    // perform 'ubus call DeviceInfo get'
    amxc_var_t* deviceInfo = gmap_self_call_deviceinfo_get();
    if(!deviceInfo) {
        SAH_TRACEZ_ERROR(ME, "no answer received on 'DeviceInfo _get' call");
        success = false;
        goto exit;
    }

    deviceInfo_data = GET_ARG(deviceInfo, "DeviceInfo.");
    model = GET_CHAR(deviceInfo_data, "ModelName");
    description = GET_CHAR(deviceInfo_data, "Description");
    version = GET_CHAR(deviceInfo_data, "SoftwareVersion");

    // Set parameter values
    amxc_var_init(&hgw_params);
    amxc_var_set_type(&hgw_params, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &hgw_params, "ModelName", model);
    amxc_var_add_key(cstring_t, &hgw_params, "SoftwareVersion", version);
    amxc_var_add_key(cstring_t, &hgw_params, "Description", description);

    if(gmap_device_set(hgw_name, &hgw_params) == true) {
        SAH_TRACEZ_INFO(ME, "gmap_device_set was successful");
    } else {
        SAH_TRACEZ_ERROR(ME, "gmap_device_set failed");
        success = false;
        goto exit;
    }

exit:
    amxc_var_clean(deviceInfo_data);
    amxc_var_clean(deviceInfo);
    amxc_var_clean(&hgw_params);

    amxc_var_delete(&deviceInfo);
    SAH_TRACEZ_OUT(ME);
    return success;
}

bool gmap_self_create_hgw(const char* hgw_name) {
    // Create HGW device in gMap Server, and populate its parameters
    bool success = true;

    // Create the HGW device in GMap Server
    if(!gmap_devices_createDevice(hgw_name, "gmap-self", "self physical", false, "default")) {
        SAH_TRACEZ_ERROR(ME, "failed to create '%s'", hgw_name);
        success = false;
        goto exit;
    } else {
        SAH_TRACEZ_INFO(ME, "Created '%s'", hgw_name);
    }

    // set HGW parameter values
    if(!gmap_self_update_hgw(hgw_name)) {
        success = false;
        goto exit;
    }

exit:
    return success;
}
