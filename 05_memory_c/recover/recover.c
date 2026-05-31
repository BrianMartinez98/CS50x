#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <strings.h>

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    char *filename;
    if (argc == 2)
    {
        filename = argv[1];
    }
    else
    {
        printf("ERROR: Not correct number of arguments\n");
        return 1;
    }

    FILE *f = fopen(filename, "r");
    if(f == NULL)
    {
        printf("ERROR: Could not open %s.\n", argv[1]);
        return 2;
    }
    FILE *newf = NULL;
    BYTE buffer[512];
    int jpg = 0;
    char name[8] = {0};
    while(fread(buffer, sizeof(buffer), 1, f) == 1)  // 512 bytes chunks
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            if(newf != NULL)
            {
                fclose(newf);
            }
            sprintf(name, "%03i.jpg", jpg++);
            newf = fopen(name, "w");
        }

        if (newf != NULL)
            fwrite(buffer, sizeof(buffer), 1, newf);
    }

     // close last opened outptr
     if (newf != NULL)
     {
      fclose(newf);
     }

    //close input file (forensic image)
      fclose(f);

    return 0;

}
