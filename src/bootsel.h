#ifndef BOOTSEL_H
#define BOOTSEL_H

#include <efivar/efivar.h>


typedef struct {
    efi_guid_t *guid;
    char *varname;
} efivar_t;

typedef struct {
    efivar_t boot_current;
    efivar_t boot_option_support;
    efivar_t boot_order;
    efivar_t *boot_options;
    uint32_t boot_options_n;

} boot_info_t;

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
