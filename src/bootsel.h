#ifndef BOOTSEL_H
#define BOOTSEL_H

#include <efivar/efivar.h>


typedef struct {
    char *varname;
    efi_guid_t *guid;
    uint8_t *data;
    size_t data_size;
    uint32_t attributes;
    uint16_t num;
} efivar_t;

typedef struct {
    efivar_t boot_current;
    efivar_t boot_option_support;
    efivar_t boot_order;
    efivar_t *boot_options;
    uint32_t boot_options_n;

} boot_info_t;

// /**
//  * Taken from efibootmgr source code, slightly edited
//  */
// typedef struct {
//     char *name;
//     efi_guid_t guid;
// } var_entry_t;

constexpr int NUM_BOOT_VARS = 3;

extern void print_efivar(efivar_t *efivar);

extern void print_boot_info(boot_info_t *boot_info);

/**
 * Initialize boot info struct and read all boot info
 */
extern int get_boot_info(boot_info_t *boot_info);

extern int fill_boot_info(efivar_t *efivar_src, efivar_t *efivar_target);

extern void free_efivar(efivar_t *efivar);

extern void free_boot_info(boot_info_t *boot_info);

#endif /* BOOTSEL_H */
