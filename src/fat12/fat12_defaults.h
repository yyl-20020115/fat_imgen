/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#ifndef FAT12_DEFAULTS_H
#define FAT12_DEFAULTS_H

/* The default amount of sectors per clusters. */
#define FAT12_DEF_SECTORS_PER_CLUSTER 1

/* The default amount of bytes per sector. */
#define FAT12_DEF_BYTES_PER_SECTOR 512

/* The default cluster size. */
#define FAT12_DEF_CLUSTER_SIZE (FAT12_DEF_SECTORS_PER_CLUSTER * FAT12_DEF_BYTES_PER_SECTOR)

/* The default number of root directory entries. */
#define FAT12_DEF_NUM_ROOT_DIR_ENTS 0xE0

/* The default number of FATs. */
#define FAT12_DEF_NUM_FATS 2

/* The default number of sectors per FAT. */
#define FAT12_DEF_SECTORS_PER_FAT 9

/* The default number of reserved sectors for a 1440 KiB floppy. */
#define FAT12_DEF_RESERVED_SECTORS 1

/* The default total amount of clusters for a 1440 KiB floppy. */
#define FAT12_DEF_TOTAL_CLUSTERS 2880

/* The default amount of clusters for data.
 * Formula: clusters - root_dir_clusters - (num_fats * sectors_per_fat) - num_boot_sectors */
#define FAT12_DEF_DATA_CLUSTERS (\
    FAT12_DEF_TOTAL_CLUSTERS - \
    (FAT12_DEF_NUM_ROOT_DIR_ENTS * 32 / FAT12_DEF_CLUSTER_SIZE) - \
    (FAT12_DEF_NUM_FATS * FAT12_DEF_SECTORS_PER_FAT) - \
    FAT12_DEF_RESERVED_SECTORS)

#endif
