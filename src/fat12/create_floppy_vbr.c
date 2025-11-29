/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"
#include "fat12_defaults.h"
#include <string.h>

/*
 * Sets the file system information for a Volume Boot Record for a 1440 KiB
 * floppy.
 *
 * Parameters:
 *   p [in/out]
 *     A pointer to the Volume Boot Record.
 *
 * Returns:
 *   Nothing.
 */
static void
set_fs_info(struct fat12_vbr *p) {

    p->fs_info.drive_number = 0x00;
    p->fs_info.head = 0;
    p->fs_info.signature = 0x29;

    memset(&p->fs_info.serial_no, 0, 4);
    memcpy(&p->fs_info.label, "NO NAME    ", sizeof(p->fs_info.label));
    memcpy(&p->fs_info.fs_type, "FAT12   ", sizeof(p->fs_info.fs_type));
}

/*
 * Creates a FAT12 Volume Boot Record for a 1440 KiB floppy while leaving the
 * code in the boot sector (which starts at offset 0x3E) intact.
 *
 * Parameters:
 *   p [out]
 *     A pointer to the Volume Boot Record.
 *
 * Returns:
 *   Nothing.
 */
void
fat12_create_floppy_vbr(struct fat12_vbr *p) {

    /* x86 'jmp' instruction to jump over the BPB */
    p->jump[0] = 0xEB;
    p->jump[1] = 0xFE;
    p->jump[2] = 0x90;

    set_fs_info(p);

    memcpy(&p->oem_id, "MSWIN4.1", 8);
    p->bpb.bytes_per_sector = FAT12_DEF_BYTES_PER_SECTOR;
    p->bpb.sectors_per_cluster = FAT12_DEF_SECTORS_PER_CLUSTER;
    p->bpb.num_reserved_sectors = FAT12_DEF_RESERVED_SECTORS;
    p->bpb.num_fats = FAT12_DEF_NUM_FATS;
    p->bpb.num_root_dir_ents = FAT12_DEF_NUM_ROOT_DIR_ENTS;
    p->bpb.total_sectors = FAT12_DEF_TOTAL_CLUSTERS;
    p->bpb.media_id = 0xF0; /* Most commonly used value for removable media. */
    p->bpb.sectors_per_fat = FAT12_DEF_SECTORS_PER_FAT;
    p->bpb.sectors_per_track = 0x12;
    p->bpb.num_heads = 2;
    p->bpb.hidden_sectors = 0;
    p->bpb.total_sectors_large = 0;
}
