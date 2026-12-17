#include <main/shell/commands.h>
#include <main/shell/shell.h>

#include <lib/stdio.h>
#include <lib/stdio/number.h>

#include <arch/x86_64/boot_data.h>
#include <arch/x86_64/io.h>

extern boot_info_t *boot_info;
extern shell_state_t shell_state;

extern char BITMAP_PTR;

void command_lol(int argc, char **argv) {
    printf("lol\n");
}

void command_help(int argc, char **argv) {
    printf("Available commands:\n");
    for (
        int i = 0;
        i < sizeof(commands) / sizeof(shell_command_t);
        i++
    ) {
        printf("    '%s': %s\n", commands[i].name, commands[i].desc);
    }
}

void command_clear(int argc, char **argv) {
    printf("\x1b[2J\x1b[H");
}

void command_welcome(int argc, char **argv) {
    printf("Liam Kerr's LoL Operating System\n");
    printf("Version 0.1; Copyright (C) 2026 Liam Kerr\n");
    printf("~~  This is free software, and you are welcome to redistribute it\n");
    printf("~~  under certain conditions; type `show c' for details.\n");
    printf("~~  This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'\n\n");
}

void command_sysinfo(int argc, char **argv) {
    //volatile boot_info_t *boot_info = (volatile boot_info_t *)&BOOT_INFO_ADDR;

    printf(
        "\n"
        "OS Name:         Liam's lolOS\n"
        "OS Version:      0.1\n"
        "OS Manufacturer: Liam Kerr\n"
        "System Type:     x64-based PC\n"
        "BIOS Version:    SeaBIOS (version rel-1.17.0)\n"
        "\n"
    );

    printf(
        "Boot Drive #:    %#X\n"
        "Kernel Addr:     %#X\n"
        "Kernel Size:     %#X\n"
        "\n",
        boot_info->boot_drive,
        boot_info->kernel_address,
        boot_info->kernel_size
    );
}

void command_bootinfo(int argc, char **argv) {
    //volatile boot_info_t *boot_info = (volatile boot_info_t *)&BOOT_INFO_ADDR;
    mem_info_entry_t *mem_desc = (mem_info_entry_t*)boot_info->memory_map_address;

    //printf("%X\n", boot_info);

    printf(
        "\n"
        "Memory Map Addr:      %#X\n"
        "Memory Map Count:     %#X\n"
        "Reserved Memory Size: %#X\n"
        "Bitmap Addr:          %#X\n"
        "\n",
        boot_info->memory_map_address,
        boot_info->memory_map_count,
        boot_info->reserved_mem_size,
        (uint8_t*)(uintptr_t)&BITMAP_PTR
    );

    for (int i = 0; i < *(uint64_t*)boot_info->memory_map_count; i++) {
        int cursor = 0;

        //if (mem_desc[i].length == 0) continue;

        cursor +=
            printf(
                "Base Address: %#X ",
                mem_desc[i].base_address
            );

        while (cursor != 26) {
            putchar(' ');
            cursor++;
        }

        cursor +=
            printf(
                "Length: %#X ",
                mem_desc[i].length
            );

        while (cursor != 45) {
            putchar(' ');
            cursor++;
        }

        printf(
            "Type: %#X  ",
            mem_desc[i].type
        );

        printf(
            "ACPI Ext Att: %#X\n",
            mem_desc[i].ACPI_ext_att
        );
    }

    putchar('\n');
}

void command_echo(int argc, char **argv) {
    printf(
        "%s\n",
        argv[1]
    );
}

void command_show(int argc, char **argv) {
    if (strcmpb(argv[1], "c")) {
        /*printf(
            "~~  Conveying Verbatim Copies.\n\n"
            "  You may convey verbatim copies of the Program's source code as you\n"
            "receive it, in any medium, provided that you conspicuously and\n"
            "appropriately publish on each copy an appropriate copyright notice;\n"
            "keep intact all notices stating that this License and any\n"
            "non-permissive terms added in accord with section 7 apply to the code;\n"
            "keep intact all notices of the absence of any warranty; and give all\n"
            "recipients a copy of this License along with the Program.\n\n"
        );

        printf(
            "~~ Conveying Modified Source Versions\n\n"
            "  You may convey a work based on the Program, or the modifications to\n"
            "produce it from the Program, in the form of source code under the\n"
            "terms of section 4, provided that you also meet all of these conditions:\n"

            "    a) The work must carry prominent notices stating that you modified\n"
            "    it, and giving a relevant date.\n"

            "    b) The work must carry prominent notices stating that it is\n"
            "    released under this License and any conditions added under section\n"
            "    7.  This requirement modifies the requirement in section 4 to\n"
            "    'keep intact all notices'.\n"

            "    c) You must license the entire work, as a whole, under this\n"
            "    License to anyone who comes into possession of a copy.  This\n"
            "    License will therefore apply, along with any applicable section 7\n"
            "    additional terms, to the whole of the work, and all its parts,\n"
            "    regardless of how they are packaged.  This License gives no\n"
            "    permission to license the work in any other way, but it does not\n"
            "    invalidate such permission if you have separately received it.\n"

            "    d) If the work has interactive user interfaces, each must display\n"
            "    Appropriate Legal Notices; however, if the Program has interactive\n"
            "    interfaces that do not display Appropriate Legal Notices, your\n"
            "    work need not make them do so.\n"
        );

        printf("Read more at: 'https://www.gnu.org/licenses/gpl-3.0.en.html'\n");*/

        printf(
            "~~  Conveying Verbatim Copies and Modified Source Versions Information.\n\n"
            "Please see sections 4 & 5 at: 'https://www.gnu.org/licenses/gpl-3.0.en.html'\n"
        );
    } else if (strcmpb(argv[1], "w")) {
        /*printf(
            "~~  Disclaimer of Warranty.\n\n"
            "  THERE IS NO WARRANTY FOR THE PROGRAM, TO THE EXTENT PERMITTED BY\n"
            "APPLICABLE LAW.  EXCEPT WHEN OTHERWISE STATED IN WRITING THE COPYRIGHT\n"
            "HOLDERS AND/OR OTHER PARTIES PROVIDE THE PROGRAM 'AS IS' WITHOUT WARRANTY\n"
            "OF ANY KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO,\n"
            "THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR\n"
            "PURPOSE.  THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE PROGRAM\n"
            "IS WITH YOU.  SHOULD THE PROGRAM PROVE DEFECTIVE, YOU ASSUME THE COST OF\n"
            "ALL NECESSARY SERVICING, REPAIR OR CORRECTION.\n\n"
        );

        printf("Read more at: 'https://www.gnu.org/licenses/gpl-3.0.en.html'\n");*/

        printf(
            "~~  Disclaimer of Warranty.\n\n"
            "Please see section 15 at: 'https://www.gnu.org/licenses/gpl-3.0.en.html'\n"
        );
    } else if (strcmpb(argv[1], "-h") || strcmpb(argv[1], "--help")) {
        printf(
            "Useage: show [OPTION]\n"
            "Options:\n"
            "    c: Display copyright info\n"
            "    w: Display warranty info\n"
            "    -h, --help: Display help info\n\n"
        );
    } else {
        printf("Invalid argument; please enter 'c' or 'w'\n");
    }
}

void command_exit(int argc, char **argv) {
    shell_state.exit_code = string_to_int(argv[1]);
    shell_state.exit_flag = 1;
}

void command_bye(int argc, char **argv) {
    printf("See ya!\n");
    io_outw(0x604, 0x2000);
}

static void __unknown_command(char* title) {
    printf("'%s' is not recognised as a command; please try again.\n", title);
}

void dispatch_command(int argc, char **argv) {
    for (
        int i = 0;
        i <= sizeof(commands) / sizeof(shell_command_t);
        i++
    ) {
        if (strcmpb(commands[i].name, argv[0])) {
            commands[i].handler(argc, argv);
            return;
        }
    }

    __unknown_command(argv[0]);
}