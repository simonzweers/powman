#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "bootsel.h"
#include "utils.h"


void print_efivar(efivar_t *efivar) {
    printf(
        "Name: %30s GUID: %x %x %x %x e[6]\n",
        efivar->varname,
        efivar->guid->a,
        efivar->guid->b,
        efivar->guid->c,
        efivar->guid->d
    );
}

void print_boot_info(boot_info_t *boot_info) {
    print_efivar(&boot_info->boot_current);
    print_efivar(&boot_info->boot_option_support);
    print_efivar(&boot_info->boot_order);
    for (int i = 0; i < boot_info->boot_options_n; ++i) {
        efivar_t *target = &boot_info->boot_options[i];
        print_efivar(target);
    }
}

int get_boot_info(boot_info_t *boot_info) {
    efivar_t var = {0};
    // efivar_t var_target = {};
    int exists_next_var = efi_variables_supported();
    memset(boot_info, 0, sizeof(boot_info_t));

    if ((exists_next_var =
             efi_get_next_variable_name(&var.guid, &var.varname)) > 0) {
        fill_boot_info(&var, &boot_info->boot_current);
    }
    if ((exists_next_var =
             efi_get_next_variable_name(&var.guid, &var.varname)) > 0) {
        fill_boot_info(&var, &boot_info->boot_option_support);
    }
    if ((exists_next_var =
             efi_get_next_variable_name(&var.guid, &var.varname)) > 0) {
        fill_boot_info(&var, &boot_info->boot_order);
    }
    // Populate thing with boot entries
    while ((exists_next_var =
                efi_get_next_variable_name(&var.guid, &var.varname)) > 0) {

        if (!starts_with(var.varname, "Boot")) {
            continue;
        }
        // Reallocate array
        boot_info->boot_options_n++;
        efivar_t *new_array = realloc(
            boot_info->boot_options,
            boot_info->boot_options_n * sizeof(efivar_t)
        );
        if (new_array == NULL) { continue; }
        // Pointer is safe to write to
        boot_info->boot_options = new_array;
        efivar_t *target =
            &boot_info->boot_options[boot_info->boot_options_n - 1];
        fill_boot_info(&var, target);
    }
    return 0;
    // if (starts_with(var.varname, "Boot")) {
    // 	// Print entry with name and GUID
    // }
}

int fill_boot_info(efivar_t *efivar_src, efivar_t *efivar_target) {
    // Memory allocation should be done here because of the variable name which is a string.
    uint32_t efi_guid_size = sizeof(efi_guid_t);
    efivar_target->guid = malloc(efi_guid_size);
    memcpy(efivar_target->guid, efivar_src->guid, efi_guid_size);

    uint32_t efi_name_len = strlen(efivar_src->varname);
    efivar_target->varname = malloc(efi_name_len + 1);
    efivar_target->varname[efi_name_len] = 0;
    strcpy(efivar_target->varname, efivar_src->varname);

    return 0;
}

void free_efivar(efivar_t *efivar) {
    free(efivar->guid);
    free(efivar->varname);
}


void free_boot_info(boot_info_t *boot_info) {
    free_efivar(&boot_info->boot_current);
    free_efivar(&boot_info->boot_option_support);
    free_efivar(&boot_info->boot_order);
    // free every boot option
    for (int i = 0; i < boot_info->boot_options_n; ++i) {
        efivar_t *target = &boot_info->boot_options[i];
        free_efivar(target);
    }
    free(boot_info->boot_options);
}
