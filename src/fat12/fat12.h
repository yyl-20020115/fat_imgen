/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#ifndef FAT12_H
#define FAT12_H

#include "compiler_specific.h"
#include <stdint.h>
#include <string.h>

/* The amount of reserved entries in the FAT. */
#define FAT12_RESERVED_FAT_ENTRIES 2

/* End-of-cluster (EOC) chain marker. */
#define FAT12_EOC_MARK 0xFFF

/* Minimum EOC mark value, anything larger than or equal to it should be
 * treated as an EOC mark. */
#define FAT12_EOC_MARK_MIN 0xFF8

/* Free directory entry marker. */
#define FAT12_FREE_DIR_ENT 0xE5

/* End of directory entry array, following entries are also free. */
#define FAT12_EODEA 0x00

#define FAT12_ATTR_READ_ONLY    0x01
#define FAT12_ATTR_HIDDEN       0x02
#define FAT12_ATTR_SYSTEM       0x04
#define FAT12_ATTR_VOL_LABEL    0x08
#define FAT12_ATTR_DIRECTORY    0x10
#define FAT12_ATTR_ARCHIVE      0x20

/* FAT12 BIOS Parameter Block.
 * The structure's length is 25 bytes.
 * The name BPB has its origins in the design of MS/PC-DOS version 2.0,
 * it refers to the "Basic Input/Output System" of the operating system. */
struct fat12_bpb {
    uint16_t bytes_per_sector;          /* Usually =512. */
    uint8_t  sectors_per_cluster;
    uint16_t num_reserved_sectors;      /* Usually =1. */
    uint8_t  num_fats;                  /* Usually =2. */
    uint16_t num_root_dir_ents;
    uint16_t total_sectors;             /* 0 if num sectors > 65535. */
    uint8_t  media_id;                  /* Media ID byte. Usually =0xF0. */
    uint16_t sectors_per_fat;
    uint16_t sectors_per_track;
    uint16_t num_heads;
    uint32_t hidden_sectors;            /* Count of hidden sectors preceding the partition.
                                         * Should be set to zero if the media is not partitioned. */
    uint32_t total_sectors_large;       /* 0 if num sectors <= 65535. */
} ATTRIBUTE_PACKED;

/* FAT12 file system information structure. */
/* The structure's length is 26 bytes. */
struct fat12_fs_info {
    uint8_t drive_number;       /* Identical to values returned by BIOS INT 0x13.
                                 * 0x00 for floppy disks and 0x80 for harddisks. */
    uint8_t head;               /* Reserved (used by Windows NT for flags).
                                 * Must be set to zero. */
    uint8_t signature;          /* Extended Boot Signature, must be 0x28 or 0x29 */
    uint8_t serial_no[4];       /* Serial number, can be ignored (set to zero). */
    char    label[11];          /* Volume label, padded right with spaces. */
    char    fs_type[8];         /* File system type. This string represents the
                                 * FAT file system type, padded right with spaces.
                                 * Usually is "FAT12   ", "FAT16   ", or "FAT     ".
                                 * Programs should not rely on its value. */
} ATTRIBUTE_PACKED;

/* FAT12 Volume Boot Record.
 * The structure's length is 512 bytes. */
struct fat12_vbr {
    uint8_t              jump[3];        /* Jump instruction to boot code.
                                          * Near JMP or short JMP plus a NOP. */
    char                 oem_id[8];      /* Most supported value is "MSWIN4.1". */
    struct fat12_bpb     bpb;            /* BIOS Parameter Block. */
    struct fat12_fs_info fs_info;        /* File system information. */
    uint8_t              boot_code[448];
    uint8_t              magic[2];       /* Usually =[0x55, 0xAA]. */
} ATTRIBUTE_PACKED;

/* The structure's length is 1 byte. */
struct fat12_attrib {
    unsigned int read_only:1;   /* Byte 0. */
    unsigned int hidden:1;
    unsigned int system:1;
    unsigned int volume_label:1;
    unsigned int directory:1;
    unsigned int archive:1;
    unsigned int reserved:2;    /* Byte 6 and 7. */
} ATTRIBUTE_PACKED;

/* The structure's length is 2 bytes. */
struct fat12_dos_time {
    unsigned int two_secs:5;    /* Low 5 bits: 2-second increments. */
    unsigned int minutes:6;     /* Middle 6 bits: minutes. */
    unsigned int hours:5;       /* High 5 bits: hours (0-23). */
} ATTRIBUTE_PACKED;

/* The structure's length is 2 bytes. */
struct fat12_dos_date {
    unsigned int date:5;        /* Low 5 bits: date (1-31). */
    unsigned int month:4;       /* Middle 4 bits: month (1-12). */
    unsigned int year:7;        /* High 7 bits: year - 1980. */
} ATTRIBUTE_PACKED;

/* The structure's length is 32 bytes. */
struct fat12_dir_ent {
    union {
        struct {
            char name[8];               /* ALL-CAPS, pad right with spaces. */
            char ext[3];                /* ALL-CAPS, pad right with spaces. */
        } sep; /* 'sep' means 'separated'. */
        char full[11];                  /* ALL-CAPS, pad right with spaces. */
    } name_u;
    struct  fat12_attrib  attrib;       /* File attribute byte. */
    uint8_t               reserved;     /* =0 */
    uint8_t               ctime_ms;     /* File creation time, 10ms units. */
    struct fat12_dos_time ctime;        /* File creation time, in DOS format. */
    struct fat12_dos_date cdate;        /* File creation date, in DOS format. */
    struct fat12_dos_date adate;        /* DOS date of last file access. */
    uint16_t              st_clust_msw; /* High 16 bits of starting cluster (FAT32). */
    struct fat12_dos_time mtime;        /* DOS time of last file modification. */
    struct fat12_dos_date mdate;        /* DOS date of last file modification. */
    uint16_t              st_clust;     /* Starting cluster. */
    uint32_t              file_size;    /* The file size in bytes. */
} ATTRIBUTE_PACKED;

/* Forward declarations. */
struct fat12_sfn;

uint16_t                fat12_alloc_cluster(char *);
void                    fat12_create_floppy_vbr(struct fat12_vbr *);
int                     fat12_file_extract(char *, const char *, const char *);
int                     fat12_file_insert(char *, uint32_t, const char *,
                                          const char *, int);
struct fat12_dir_ent    *fat12_find_file(char *, const struct fat12_sfn *);
uint16_t                fat12_find_free_cluster(const char *);
struct fat12_dir_ent    *fat12_find_free_dir_ent(char *);
void                    fat12_free_clusters(char *, struct fat12_dir_ent *);
uint16_t                fat12_get_cluster(const char *, uint16_t);
char                    *fat12_get_cluster_data_pointer(char *, uint16_t);
uint32_t                fat12_get_free_space(const char *);
void                    fat12_get_sfn(const char *, struct fat12_sfn *);
int                     fat12_is_free_dir_ent(const struct fat12_dir_ent *);
void                    fat12_set_cluster(char *, uint16_t, uint16_t);
void                    fat12_sfn_to_full(const char *, char *);
void                    fat12_stamp_entry(struct fat12_dir_ent *, int, int,
                                          int);

#endif
