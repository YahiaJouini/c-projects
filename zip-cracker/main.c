#include <linux/limits.h>
#include <stdio.h>
#include <string.h>

#include "zip.h"

int main() {
    printf("Program is running \n");

    const char zip_path[PATH_MAX] = "/home/yahia/projects/zip-cracker/test.zip";

    printf("Path %s \n", zip_path);

    int zip_err = 0;
    zip_t* archive = NULL;

    if ((archive = zip_open(zip_path, ZIP_RDONLY, &zip_err)) == NULL) {
        zip_error_t zip_error;
        zip_error_init(&zip_error);
        zip_error_init_with_code(&zip_error, zip_err);
        printf("Error opening the zip file : \n %s \n", zip_error_strerror(&zip_error));
        return 0;
    }

    // test open the first file (check for encryption)
    zip_file_t* file_ptr = NULL;

    zip_file_t* file = NULL;
    // password is aojs

    int pass_size = 0;
    char password[8] = {"0000000"};

    while (pass_size < 8) {
        int reached_end = 0;
        for (int i = 0; i <= pass_size; i++) {
            for (int c = 97; c < 124; c++) {
            }
        }
        while ((file = zip_fopen_index_encrypted(archive, 0, 0, password)) == NULL &&
               !reached_end) {
            strcpy(password, "aojs");
            if (!file) {
                zip_error_t* ze = zip_get_error(archive);
                fprintf(stderr, "zip_fopen failed: %s\n", zip_error_strerror(ze));
            }
        }
    }
    printf("Successfully opened the file \n");

    zip_close(archive);
    zip_fclose(file);
    return 0;
}
