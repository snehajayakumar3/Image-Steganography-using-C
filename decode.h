#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>
#include "common.h"
typedef struct DecodeInfo
{
   char *stego_img_fname;
   FILE *stego_image_fptr;
   char secret_extn[7];
   int secret_extn_size;
    unsigned long int secret_file_size;

    /* Output Secret File info */
    char *output_fname;
    FILE *output_fptr;

}DecodeInfo;

Status validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status open_decode_files(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode 1 byte from 8 image bytes */
Status decode_1byte_from_lsb(char *buffer_8, char *data);
Status decode_4byte_from_lsb(char *buffer_32, int *data);
Status decode_secret_file_extn_size(DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);


#endif

