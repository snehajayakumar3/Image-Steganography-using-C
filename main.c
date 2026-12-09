
#include <stdio.h>
#include "common.h"
#include "encode.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    if (argc == 1)
    {
        printf("Error, number of arguments is less than expected.\n");
        return 1;
    }

    int opr = check_operation(argv[1]);

    // Encoding
    if (opr == encode)
    {
        EncodeInfo encodeInfo;

        if (argc < 4 || argc > 5)
        {
            printf("Error, encode arguments beyond limit.\n");
            return 1;
        }

        if (validate_encode_args(argv, &encodeInfo) != success)
        {
            printf("Encoding argument validation failed.\n");
            return 1;
        }

        printf("Validation successful.\n");

        if (do_encoding(argv, &encodeInfo) == success)
        {
            printf("Encoding completed successfully.\n");
        }
        else
        {
            printf("Encoding failed.\n");
            return 1;
        }
    }

    // Decoding
    else if (opr == decode)
    {
        DecodeInfo decodeInfo;

        if (argc < 3 || argc > 4)
        {
            printf("Error, decode arguments beyond limit.\n");
            return 1;
        }

        if (validate_decode_args(argv, &decodeInfo) != success)
        {
            printf("Decode argument validation failed.\n");
            return 1;
        }

        printf("Decode argument validation successful.\n");

        if (open_decode_files(&decodeInfo) != success)
        {
            printf("Failed to open decode files.\n");
            return 1;
        }

        printf("Decode files opened successfully.\n");

        if (do_decoding(&decodeInfo) == success)
        {
            printf("Decoding successful!\n");
            printf("Secret extension: %s\n", decodeInfo.secret_extn);
            printf("Secret file size: %lu\n", decodeInfo.secret_file_size);
        }
        else
        {
            printf("Decoding failed!\n");
            fclose(decodeInfo.stego_image_fptr);
            fclose(decodeInfo.output_fptr);
            return 1;
        }

        fclose(decodeInfo.stego_image_fptr);
        fclose(decodeInfo.output_fptr);
    }
    else
    {
        printf("Error, unsupported operation.\n");
        return 1;
    }

    return 0;
}
