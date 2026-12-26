#include <efivar/efivar.h>
#include <stdio.h>
#include <stdlib.h>

#include "bootsel.h"

int main() {
    printf("Welcome to powman\n");

    const int efi_vars_supp = efi_variables_supported();
    printf("Efi vars supported: %b\n", efi_vars_supp);
    if (!efi_vars_supp) return EXIT_FAILURE;

    // Needs to be initialized to 0 for realloc to work properly
    boot_info_t bootinfo = {0};

    get_boot_info(&bootinfo);
    print_boot_info(&bootinfo);
    free_boot_info(&bootinfo);

    return EXIT_SUCCESS;
}
