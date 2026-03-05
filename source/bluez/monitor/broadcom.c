/*
 *
 *  BlueZ - Bluetooth protocol stack for Linux
 *
 *  Copyright (C) 2011-2014  Intel Corporation
 *  Copyright (C) 2002-2010  Marcel Holtmann <marcel@holtmann.org>
 *
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <stdio.h>

#include "src/shared/util.h"
#include "display.h"
#include "packet.h"
#include "lmp.h"
#include "ll.h"
#include "vendor.h"
#include "broadcom.h"
#ifdef __TIZEN_PATCH__
#include "uuid.h"
#endif

static void print_status(uint8_t status)
{
	packet_print_error("Status", status);
}

static void null_cmd(const void *data, uint8_t size)
{
}

static void status_rsp(const void *data, uint8_t size)
{
	uint8_t status = get_u8(data);

	print_status(status);
}

static void write_bd_addr_cmd(const void *data, uint8_t size)
{
	packet_print_addr("Address", data, false);
}

static void enable_usb_hid_emulation_cmd(const void *data, uint8_t size)
{
	uint8_t enable = get_u8(data);
	const char *str;

	switch (enable) {
	case 0x00:
		str = "Bluetooth mode";
		break;
	case 0x01:
		str = "HID Mode";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Enable: %s (0x%2.2x)", str, enable);
}

static void write_ram_cmd(const void *data, uint8_t size)
{
	uint32_t addr = get_le32(data);

	print_field("Address: 0x%8.8x", addr);

	packet_hexdump(data + 4, size - 4);
}

static void launch_ram_cmd(const void *data, uint8_t size)
{
	uint32_t addr = get_le32(data);

	print_field("Address: 0x%8.8x", addr);
}

#ifdef __TIZEN_PATCH__
static void set_advt_param_multi_subcmd(const void *data, uint8_t size)
{
	uint8_t adv_instance = get_u8(data + size - 2);
	int8_t tx_power = *((int8_t *)(data + size - 1));

	print_le_set_adv_parameters_cmd(data, size - 2);

	print_field("Advertising Instance: %u", adv_instance);
	print_field("TX Power: %d", tx_power);
}

static void set_advt_data_subcmd(const void *data, uint8_t size)
{
	uint8_t adv_instance = get_u8(data + size - 1);

	print_le_set_adv_data_cmd(data, size - 1);

	print_field("Advertising Instance: %u", adv_instance);
}

static void set_scan_rsp_data_multi_subcmd(const void *data, uint8_t size)
{
	uint8_t adv_instance = get_u8(data + size - 1);

	print_le_set_scan_rsp_data_cmd(data, size - 1);

	print_field("Advertising Instance: %u", adv_instance);
}

static void set_random_addr_multi_subcmd(const void *data, uint8_t size)
{
	uint8_t adv_instance = get_u8(data + size - 1);

	print_le_set_random_address_cmd(data, size - 1);

	print_field("Advertising Instance: %u", adv_instance);
}

static void set_adv_enable_multi_subcmd(const void *data, uint8_t size)
{
	uint8_t adv_instance = get_u8(data + size - 1);

	print_le_set_adv_enable_cmd(data, size - 1);

	print_field("Advertising Instance: %u", adv_instance);
}

static void enable_custom_feature_subcmd(const void *data, uint8_t size)
{
	uint8_t enable = get_u8(data);
	const char *str;

	switch (enable) {
	case 0x00:
		str = "Disable";
		break;
	case 0x01:
		str = "Enable";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("%s offloaded RPA feature (0x%2.2x)", str, enable);
}

static void add_irk_to_list_subcmd(const void *data, uint8_t size)
{
	uint8_t addr_type = get_u8(data + 16);
	const uint8_t *addr = data + 17;
	const char *str;

	print_field("LE IRK (1st byte LSB)");
	packet_hexdump(data, 16);

	switch (addr_type) {
	case 0x00:
		str = "Public Address";
		break;
	case 0x01:
		str = "Random Address";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Address type : %s (0x%2.2x)", str, addr_type);
	print_field("Address : %2.2X:%2.2X:%2.2X:%2.2X:%2.2X:%2.2X",
			addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);
}

static void remove_irk_from_list_subcmd(const void *data, uint8_t size)
{
	uint8_t addr_type = get_u8(data);
	const uint8_t *addr = data + 1;
	const char *str;

	switch (addr_type) {
	case 0x00:
		str = "Public Address";
		break;
	case 0x01:
		str = "Random Address";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Address type : %s (0x%2.2x)", str, addr_type);
	print_field("Address : %2.2X:%2.2X:%2.2X:%2.2X:%2.2X:%2.2X",
			addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);
}

static void read_irk_list_entry_subcmd(const void *data, uint8_t size)
{
	uint8_t index = get_u8(data);

	print_field("LE Read IRK List entry index : %u", index);
}

static void apcf_enable_subcmd(const void *data, uint8_t size)
{
	uint8_t enable = get_u8(data);
	const char *str;

	switch (enable) {
	case 0x00:
		str = "Disable";
		break;
	case 0x01:
		str = "Enable";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("%s APCF feature (0x%2.2x)", str, enable);
}

static const struct {
	uint8_t bit;
	const char *str;
} apcf_feature_table[] = {
	{  0, "Broadcast Address filter"	},
	{  1, "Service Data Change filter"	},
	{  2, "Service UUID check"		},
	{  3, "Service Solicitation UUID check"	},
	{  4, "Local Name check"		},
	{  5, "Manufacturer Data check"		},
	{  6, "Service Data check"		},
	{ }
};

static void print_apcf_feature(const char *label, uint16_t feature)
{
	int i;
	uint16_t mask;

	mask = feature;

	print_field("%s", label);

	for (i = 0; apcf_feature_table[i].str; i++) {
		if (feature & (1 << apcf_feature_table[i].bit)) {
			print_field("   %s", apcf_feature_table[i].str);
			mask &= ~(1 << apcf_feature_table[i].bit);
		}
	}

	if (mask)
		print_field("   Unknown features (0x%4.4x)", mask);
}

static void apcf_set_filtering_param_subcmd(const void *data, uint8_t size)
{
	uint8_t add = get_u8(data);
	uint8_t index = get_u8(data + 1);
	uint16_t feature_selection = get_le16(data + 2);
	uint16_t list_logic = get_le16(data + 4);
	uint16_t filter_logic = get_u8(data + 6);
	uint8_t rssi_high = get_u8(data + 8);
	uint8_t delivery_mode = get_u8(data + 9);
	uint16_t onfound_timeout = get_le16(data + 10);
	uint8_t onfound_timeout_cnt = get_u8(data + 12);
	uint8_t rssi_low = get_u8(data + 13);
	uint16_t onlost_timeout = get_le16(data + 14);
	uint16_t no_of_tracking_entries;
	const char *str;

	switch (add) {
	case 0x00:
		str = "Add";
		break;
	case 0x01:
		str = "Delete";
		break;
	case 0x02:
		str = "Clear";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Action : %s for filter [%d]", str, index);

	print_apcf_feature("Feature Selection", feature_selection);
	print_apcf_feature("List Logic Type (OR)", ~list_logic);
	print_apcf_feature("List Logic Type (AND)", list_logic);
	print_apcf_feature("Filter Logic Type (OR)", ~(filter_logic << 3));
	print_apcf_feature("Filter Logic Type (AND)", filter_logic << 3);
	print_field("RSSI High Threshold : %d dBm", rssi_high);

	switch (delivery_mode) {
	case 0x00:
		str = "Immediate";
		break;
	case 0x01:
		str = "On Found";
		break;
	case 0x02:
		str = "Batched";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Delivery_mode : %s", str);
	print_field("On Found Timeout : %d miliseconds", onfound_timeout);
	print_field("On Found Timeout Count : %d", onfound_timeout_cnt);
	print_field("RSSI Low Threshold : %d dBm", rssi_low);
	print_field("On Lost Timeout : %d miliseconds", onlost_timeout);

	if (size >= 18) {
		no_of_tracking_entries = get_le16(data + 16);
		print_field("Number of Tracking Entries : %d",
				no_of_tracking_entries);
	}
}

static void apcf_broadcaster_addr_subcmd(const void *data, uint8_t size)
{
	uint8_t add = get_u8(data);
	uint8_t index = get_u8(data + 1);
	uint8_t type = get_u8(data + 7);
	char *str;

	switch (add) {
	case 0x00:
		str = "Add";
		break;
	case 0x01:
		str = "Delete";
		break;
	case 0x02:
		str = "Clear";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Action : %s for filter [%d]", str, index);
	packet_print_addr("Address", data + 2, type == 0x00 ? false : true);
}

static void apcf_service_uuid_subcmd(const void *data, uint8_t size)
{
	uint8_t add = get_u8(data);
	uint8_t index = get_u8(data + 1);
	char *str;
	const uint8_t *uuid;
	uint16_t uuid16;
	uint32_t uuid32;


	switch (add) {
	case 0x00:
		str = "Add";
		break;
	case 0x01:
		str = "Delete";
		break;
	case 0x02:
		str = "Clear";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Action : %s for filter [%d]", str, index);

	switch ((size - 2) / 2) {
	case 2:
		uuid16 = get_le16(data + 2);
		print_field("  UUID     : %s (0x%4.4x)",
				uuid16_to_str(uuid16), uuid16);

		uuid16 = get_le16(data + 4);
		print_field("  UUID Mask: %s (0x%4.4x)",
				uuid16_to_str(uuid16), uuid16);
		break;
	case 4:
		uuid32 = get_le32(data + 2);
		print_field("  UUID     :%s (0x%8.8x)",
				uuid32_to_str(uuid32), uuid32);

		uuid32 = get_le32(data + 6);
		print_field("  UUID Mask:%s (0x%8.8x)",
				uuid32_to_str(uuid32), uuid32);
		break;
	case 16:
		uuid = data + 2;
		print_field("  UUID     :%8.8x-%4.4x-%4.4x-%4.4x-%8.8x%4.4x",
				get_le32(&uuid[12]), get_le16(&uuid[10]),
				get_le16(&uuid[8]), get_le16(&uuid[6]),
				get_le32(&uuid[2]), get_le16(&uuid[0]));
		uuid = data + 18;
		print_field("  UUID     :%8.8x-%4.4x-%4.4x-%4.4x-%8.8x%4.4x",
				get_le32(&uuid[12]), get_le16(&uuid[10]),
				get_le16(&uuid[8]), get_le16(&uuid[6]),
				get_le32(&uuid[2]), get_le16(&uuid[0]));
		break;
	default:
		print_field("Invalid UUIDs");
		packet_hexdump(data + 2, size - 2);
		break;
	}

	return;
}

static void apcf_service_solicitation_uuid_subcmd(const void *data, uint8_t size)
{
	apcf_service_uuid_subcmd(data, size);
}

static void apcf_local_name_subcmd(const void *data, uint8_t size)
{
	uint8_t add = get_u8(data);
	uint8_t index = get_u8(data + 1);
	char *str;
	char name[30] = { 0 };

	switch (add) {
	case 0x00:
		str = "Add";
		break;
	case 0x01:
		str = "Delete";
		break;
	case 0x02:
		str = "Clear";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Action : %s for filter [%d]", str, index);

	memcpy(name, data + 2, size - 2 < 29 ? size - 2 : 29);
	print_field("Local Name : %s", name);
}

static void apcf_manufacturer_data_subcmd(const void *data, uint8_t size)
{
	uint8_t add = get_u8(data);
	uint8_t index = get_u8(data + 1);
	char *str;

	switch (add) {
	case 0x00:
		str = "Add";
		break;
	case 0x01:
		str = "Delete";
		break;
	case 0x02:
		str = "Clear";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Action : %s for filter [%d]", str, index);

	print_field("Manufacturer data");
	packet_hexdump(data + 2, (size - 2 ) / 2);

	print_field("Manufacturer data Mask");
	packet_hexdump(data + 2 + (size - 2) / 2, (size - 2 ) / 2);
}

static void apcf_service_data_subcmd(const void *data, uint8_t size)
{
	uint8_t add = get_u8(data);
	uint8_t index = get_u8(data + 1);
	char *str;

	switch (add) {
	case 0x00:
		str = "Add";
		break;
	case 0x01:
		str = "Delete";
		break;
	case 0x02:
		str = "Clear";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Action : %s for filter [%d]", str, index);

	print_field("Service data");
	packet_hexdump(data + 2, (size - 2 ) / 2);

	print_field("Service data Mask");
	packet_hexdump(data + 2 + (size - 2) / 2, (size - 2 ) / 2);
}

struct subcmd_data {
	uint8_t subcmd;
	const char *str;
	void (*cmd_func) (const void *data, uint8_t size);
	uint8_t cmd_size;
	bool cmd_fixed;
};

static void print_subcmd(const struct subcmd_data *subcmd_data,
					const void *data, uint8_t size)
{
	const char *subcmd_color;

	if (subcmd_data->cmd_func)
		subcmd_color = COLOR_BLUE;
	else
		subcmd_color = COLOR_WHITE_BG;

	print_indent(6, subcmd_color, "", subcmd_data->str, COLOR_OFF,
					" (0x%2.2x)", subcmd_data->subcmd);

	if (!subcmd_data->cmd_func) {
		packet_hexdump(data, size);
		return;
	}

	if (subcmd_data->cmd_fixed) {
		if (size != subcmd_data->cmd_size) {
			print_text(COLOR_ERROR, "invalid packet size");
			packet_hexdump(data, size);
			return;
		}
	} else {
		if (size < subcmd_data->cmd_size) {
			print_text(COLOR_ERROR, "too short packet");
			packet_hexdump(data, size);
			return;
		}
	}

	subcmd_data->cmd_func(data, size);
}

static const struct subcmd_data le_multi_advt_table[] = {
	{ 0x01, "LE Set Advertising Parameters Multi Sub Command",
		set_advt_param_multi_subcmd, 23, true },
	{ 0x02, "LE Set Advertising Data Multi Sub Command",
		set_advt_data_subcmd, 33, false },
	{ 0x03, "LE Set Scan Response Data Multi Sub Command",
		set_scan_rsp_data_multi_subcmd, 33, false },
	{ 0x04, "LE Set Random Address Multi Sub Command",
		set_random_addr_multi_subcmd, 7, true },
	{ 0x05, "LE Set Advertise Enable Multi Sub Command",
		set_adv_enable_multi_subcmd, 2, true },
	{ }
};

static void le_multi_advt_cmd(const void *data, uint8_t size)
{
	uint8_t subcmd = *((const uint8_t *)data);
	struct subcmd_data unknown;
	const struct subcmd_data *subcmd_data = &unknown;
	int i;

	unknown.subcmd = subcmd;
	unknown.str = "Unknown Sub Command";
	unknown.cmd_func = NULL;
	unknown.cmd_size = 0;
	unknown.cmd_fixed = true;

	for (i = 0; le_multi_advt_table[i].str; i++) {
		if (le_multi_advt_table[i].subcmd == subcmd) {
			subcmd_data = &le_multi_advt_table[i];
			break;
		}
	}

	print_subcmd(subcmd_data, data + 1, size - 1);
}

static const struct subcmd_data le_rpa_offload_table[] = {
	{ 0x01, "Enable customer specific feature",
		enable_custom_feature_subcmd, 1, true },
	{ 0x02, "Add IRK to the list",
		add_irk_to_list_subcmd, 23, true },
	{ 0x03, "Remove IRK from the list",
		remove_irk_from_list_subcmd, 7, true },
	{ 0x04, "Clear IRK list",
		null_cmd, 0, true },
	{ 0x05, "Read IRK list entry",
		read_irk_list_entry_subcmd, 1, true },
	{ }
};

static void le_rpa_offload_cmd(const void *data, uint8_t size)
{
	uint8_t subcmd = *((const uint8_t *)data);
	struct subcmd_data unknown;
	const struct subcmd_data *subcmd_data = &unknown;
	int i;

	unknown.subcmd = subcmd;
	unknown.str = "Unknown Sub Command";
	unknown.cmd_func = NULL;
	unknown.cmd_size = 0;
	unknown.cmd_fixed = true;

	for (i = 0; le_rpa_offload_table[i].str; i++) {
		if (le_rpa_offload_table[i].subcmd == subcmd) {
			subcmd_data = &le_rpa_offload_table[i];
			break;
		}
	}

	print_subcmd(subcmd_data, data + 1, size - 1);
}

static const struct subcmd_data le_apcf_table[] = {
	{ 0x00, "APCF Enable",
		apcf_enable_subcmd, 1, true },
	{ 0x01, "APCF Set Filtering Parameters",
		apcf_set_filtering_param_subcmd, 15, false },
	{ 0x02, "APCF Broadcaster Address",
		apcf_broadcaster_addr_subcmd, 9, true },
	{ 0x03, "APCF Service UUID",
		apcf_service_uuid_subcmd, 2, false },
	{ 0x04, "APCF Service Solicitation UUID",
		apcf_service_solicitation_uuid_subcmd, 2, false },
	{ 0x05, "APCF Local Name",
		apcf_local_name_subcmd, 2, false },
	{ 0x06, "APCF Manufacturer Data",
		apcf_manufacturer_data_subcmd, 2, false },
	{ 0x07, "APCF Service Data",
		apcf_service_data_subcmd, 2, false },
	{ }
};

static void le_apcf_cmd(const void *data, uint8_t size)
{
	uint8_t subcmd = *((const uint8_t *)data);
	struct subcmd_data unknown;
	const struct subcmd_data *subcmd_data = &unknown;
	int i;

	unknown.subcmd = subcmd;
	unknown.str = "Unknown Sub Command";
	unknown.cmd_func = NULL;
	unknown.cmd_size = 0;
	unknown.cmd_fixed = true;

	for (i = 0; le_apcf_table[i].str; i++) {
		if (le_apcf_table[i].subcmd == subcmd) {
			subcmd_data = &le_apcf_table[i];
			break;
		}
	}

	print_subcmd(subcmd_data, data + 1, size - 1);
}
#endif

static void read_vid_pid_rsp(const void *data, uint8_t size)
{
	uint8_t status = get_u8(data);
	uint16_t vid = get_le16(data + 1);
	uint16_t pid = get_le16(data + 3);

	print_status(status);
	print_field("Product: %4.4x:%4.4x", vid, pid);
}

static void read_verbose_version_info_rsp(const void *data, uint8_t size)
{
	uint8_t status = get_u8(data);
	uint8_t chip_id = get_u8(data + 1);
	uint8_t target_id = get_u8(data + 2);
	uint16_t build_base = get_le16(data + 3);
	uint16_t build_num = get_le16(data + 5);
	const char *str;

	print_status(status);
	print_field("Chip ID: %u (0x%2.2x)", chip_id, chip_id);

	switch (target_id) {
	case 254:
		str = "Invalid";
		break;
	case 255:
		str = "Undefined";
		break;
	default:
		str = "Reserved";
		break;
	}

	print_field("Build target: %s (%u)", str, target_id);
	print_field("Build baseline: %u (0x%4.4x)", build_base, build_base);
	print_field("Build number: %u (0x%4.4x)", build_num, build_num);
}

#ifdef __TIZEN_PATCH__
static void get_vendor_capabilities_rsp(const void *data, uint8_t size)
{
	uint8_t status = get_u8(data);
	uint8_t max_advt_instances = get_u8(data + 1);
	uint8_t offloaded_resolution_of_private_address = get_u8(data + 2);
	uint16_t total_scan_results_storage = get_le16(data + 3);
	uint8_t max_irk_list_sz = get_u8(data + 5);
	uint8_t filtering_support = get_u8(data + 6);
	uint8_t max_filter = get_u8(data + 7);
	uint8_t activity_energy_info_support = get_u8(data + 8);
	uint8_t onlost_follow_per_filter = get_u8(data + 9);

	print_status(status);
	print_field("The Number of advertisement instances supported: %u",
			max_advt_instances);
	print_field("BT chip capability of RPA: %s",
			offloaded_resolution_of_private_address ?
			"Capable" : "Not Capable");
	print_field("Storage for scan results: %u bytes",
			total_scan_results_storage);
	print_field("The Number of IRK entries supported: %u", max_irk_list_sz);
	print_field("Support Filtering in BT chip: %s",
			filtering_support ? "Supported" : "Not Supported");
	print_field("The Number of filters supported: %u", max_filter);
	print_field("Supports reporting of activity and energy info: %s",
			activity_energy_info_support ?
			"Capable" : "Not Capable");
	print_field("The Number of advertisers that can be analysed for "
			"onlost per filter: %u", onlost_follow_per_filter);
}

static void le_multi_advt_rsp(const void *data, uint8_t size)
{
	uint8_t status = get_u8(data);
	uint8_t subcmd = get_u8(data + 1);
	int i;
	const char *str = "Unknown Sub Command";

	print_status(status);

	for (i = 0; le_multi_advt_table[i].str; i++) {
		if (le_multi_advt_table[i].subcmd == subcmd) {
			str = le_multi_advt_table[i].str;
			break;
		}
	}

	print_field("Multi Advertise OPcode: %s (%u)", str, subcmd);
}

static void le_rpa_offload_rsp(const void *data, uint8_t size)
{
	uint8_t status = get_u8(data);
	uint8_t subcmd = get_u8(data + 1);
	int i;
	const char *str = "Unknown Sub Command";

	print_status(status);

	for (i = 0; le_rpa_offload_table[i].str; i++) {
		if (le_rpa_offload_table[i].subcmd == subcmd) {
			str = le_rpa_offload_table[i].str;
			break;
		}
	}

	print_field("RPA Offload OPcode: %s (%u)", str, subcmd);
}

static void le_apcf_rsp(const void *data, uint8_t size)
{
	uint8_t status = get_u8(data);
	uint8_t subcmd = get_u8(data + 1);
	int i;
	const char *str = "Unknown Sub Command";

	print_status(status);

	for (i = 0; le_apcf_table[i].str; i++) {
		if (le_apcf_table[i].subcmd == subcmd) {
			str = le_apcf_table[i].str;
			break;
		}
	}

	print_field("Advertising Packet Content Filter OPcode: %s (%u)",
			str, subcmd);
}
#endif

static const struct vendor_ocf vendor_ocf_table[] = {
	{ 0x001, "Write BD ADDR",
			write_bd_addr_cmd, 6, true,
			status_rsp, 1, true },
	{ 0x018, "Update UART Baud Rate" },
	{ 0x027, "Set Sleepmode Param" },
	{ 0x02e, "Download Minidriver",
			null_cmd, 0, true,
			status_rsp, 1, true },
	{ 0x03b, "Enable USB HID Emulation",
			enable_usb_hid_emulation_cmd, 1, true,
			status_rsp, 1, true },
	{ 0x045, "Write UART Clock Setting" },
	{ 0x04c, "Write RAM",
			write_ram_cmd, 4, false,
			status_rsp, 1, true },
	{ 0x04e, "Launch RAM",
			launch_ram_cmd, 4, true,
			status_rsp, 1, true },
	{ 0x05a, "Read VID PID",
			null_cmd, 0, true,
			read_vid_pid_rsp, 5, true },
	{ 0x079, "Read Verbose Config Version Info",
			null_cmd, 0, true,
			read_verbose_version_info_rsp, 7, true },
#ifdef __TIZEN_PATCH__
	{ 0x0153, "LE Get Vendor Capabilities",
			null_cmd, 0, true,
			get_vendor_capabilities_rsp, 10, false },
	{ 0x0154, "LE Multi Advertise",
			le_multi_advt_cmd, 1, false,
			le_multi_advt_rsp, 2, true },
	{ 0x0155, "LE RPA Offload",
			le_rpa_offload_cmd, 1, false,
			le_rpa_offload_rsp, 2, false },
#if 0
	{ 0x0156, "LE Batch Scan",
			le_batch_scan_cmd, 1, false,
			le_batch_scan_rsp, 2, true },
#endif
	{ 0x0157, "LE APCF",
			le_apcf_cmd, 1, false,
			le_apcf_rsp, 2, false },
#endif
	{ }
};

const struct vendor_ocf *broadcom_vendor_ocf(uint16_t ocf)
{
	int i;

	for (i = 0; vendor_ocf_table[i].str; i++) {
		if (vendor_ocf_table[i].ocf == ocf)
			return &vendor_ocf_table[i];
	}

	return NULL;
}

void broadcom_lm_diag(const void *data, uint8_t size)
{
	uint8_t type;
	uint32_t clock;
	const uint8_t *addr;
	const char *str;

	if (size != 63) {
		packet_hexdump(data, size);
		return;
	}

	type = *((uint8_t *) data);
	clock = get_be32(data + 1);

	switch (type) {
	case 0x00:
		str = "LMP sent";
		break;
	case 0x01:
		str = "LMP receive";
		break;
	case 0x80:
		str = "LL sent";
		break;
	case 0x81:
		str = "LL receive";
		break;
	default:
		str = "Unknown";
		break;
	}

	print_field("Type: %s (%u)", str, type);
	print_field("Clock: 0x%8.8x", clock);

	switch (type) {
	case 0x00:
		addr = data + 5;
		print_field("Address: --:--:%2.2X:%2.2X:%2.2X:%2.2X",
					addr[0], addr[1], addr[2], addr[3]);
		packet_hexdump(data + 9, 1);
		lmp_packet(data + 10, size - 10, true);
		break;
	case 0x01:
		addr = data + 5;
		print_field("Address: --:--:%2.2X:%2.2X:%2.2X:%2.2X",
					addr[0], addr[1], addr[2], addr[3]);
		packet_hexdump(data + 9, 4);
		lmp_packet(data + 13, size - 13, true);
		break;
	case 0x80:
	case 0x81:
		packet_hexdump(data + 5, 7);
		llcp_packet(data + 12, size - 12, true);
		break;
	default:
		packet_hexdump(data + 9, size - 9);
		break;
	}
}

#ifdef __TIZEN_PATCH__
struct hci_vse_sec_brcm_link_loss_dbg_info{
	unsigned char	linklost_status;
	unsigned char	conn_handle;
	char	trans_pwr;
	char	rssi;
	unsigned char	ch_map[10];
	unsigned char	lmp_cmd[4];
} __packed;

static void linkloss_evt(const void *data, uint8_t size)
{

         struct hci_vse_sec_brcm_link_loss_dbg_info *ev = (void *) data;
         char *status = NULL;
         switch (ev->linklost_status) {
         case 0:
                 status = "BT_Link_Supervision_Timeout";
                 break;
         case 1:
                 status = "LE_Link_Supervision_Timeout";
                 break;
         case 2:
                 status = "BT_LMP_Timeout_Local";
                 break;
         case 3:
                 status = "BT_LMP_Timeout_Remote";
                 break;
         case 4:
                 status = "LE_LMP_Timeout";
                 break;
         case 5:
                 status = "Page_Timeout";
                 break;
         default :
                 break;
         }

	print_field("Status:%s,Handle:%02x,Trans_Pwr:%d,RSSI:%d"
		" Ch_map:%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x"
		" LMP_cmd:0x%x%x%x%x",
		status, ev->conn_handle, ev->trans_pwr, ev->rssi,
		ev->ch_map[0], ev->ch_map[1], ev->ch_map[2], ev->ch_map[3],
		ev->ch_map[4], ev->ch_map[5], ev->ch_map[6], ev->ch_map[7],
		ev->ch_map[8], ev->ch_map[9], ev->lmp_cmd[0], ev->lmp_cmd[1],
		ev->lmp_cmd[2], ev->lmp_cmd[3]);
}
#endif

static const struct vendor_evt vendor_evt_table[] = {
#ifdef __TIZEN_PATCH__
	{ 0x76, "SEC Link Loss", linkloss_evt,  18, true },
#endif
	{ }
};

const struct vendor_evt *broadcom_vendor_evt(uint8_t evt)
{
	int i;

	for (i = 0; vendor_evt_table[i].str; i++) {
		if (vendor_evt_table[i].evt == evt)
			return &vendor_evt_table[i];
	}

	return NULL;
}
