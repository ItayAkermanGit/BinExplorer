#include <stdio.h>

int main(int argc, char *argv[]){
    int i;

    if (argc < 2){
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    printf("Opening file: %s\n", filename);

    FILE *file = fopen(filename, "rb");
    if (!file){
        perror("Error opening file");
        return 1;
    }

    unsigned char buffer[16];
    size_t bytesRead;
    unsigned long address = 0;

    while ((bytesRead = fread(buffer, 1, 16, file)) > 0){
        printf("%08lx: ", address);

        for (i = 0; i < 16; i++){
            if (i < bytesRead){
                printf("%02x ", buffer[i]);
            }
            else
            {
                printf("   ");
            }
        }

        printf("   ");

        for (i = 0; i < bytesRead; i++){
            if (buffer[i] >= 32 && buffer[i] <= 126) {
                printf("%c", buffer[i]);
            }
            else {
                printf(".");
            }
        }

        printf("\n");
        address += 16;
    }

    fclose(file);
    return 0;
}