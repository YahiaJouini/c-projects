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

    return 0;
}
