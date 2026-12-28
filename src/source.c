#include "source.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


char *read_source_file(const char *filename)
{
    FILE *file = fopen(filename, "rb");

    if (file == NULL)
    {
        fprintf(stderr, "ERROR: Failed to open source file.\n");

        return NULL;
    }




    if (fseek(file, 0, SEEK_END) != 0)
    {
        fprintf(stderr, "ERROR: Failed to seek to end of file.\n");

        if (fclose(file) != 0)
        {
            fprintf(stderr, "ERROR: Failed to close source file.\n");
        }
        
        return NULL;
    }




    long file_size = ftell(file);

    if (file_size == -1L)
    {
        fprintf(stderr, "ERROR: Failed to determine file size.\n");

        if (fclose(file) != 0)
        {
            fprintf(stderr, "ERROR: Failed to close source file.\n");
        }

        return NULL;
    }




    // ensure the file_size and null terminator fit within SIZE_MAX
    if ((uintmax_t)file_size > (SIZE_MAX - 1))
    {
        fprintf(stderr, "ERROR: Allocation size overflow.\n");

        if (fclose(file) != 0)
        {
            fprintf(stderr, "ERROR: Failed to close source file.\n");
        }

        return NULL;
    }




    size_t source_size = (size_t)file_size;

    // allocate one additional byte for the null terminator
    char *source = malloc((source_size + 1) * sizeof(char));

    if (source == NULL)
    {
        fprintf(stderr, "ERROR: Memory allocation failed.\n");

        if (fclose(file) != 0)
        {
            fprintf(stderr, "ERROR: Failed to close source file.\n");
        }

        return NULL;
    }




    if (fseek(file, 0, SEEK_SET) != 0)
    {
        fprintf(stderr, "ERROR: Failed to seek to start of file.\n");

        if (fclose(file) != 0)
        {
            fprintf(stderr, "ERROR: Failed to close source file.\n");
        }

        free(source);
        return NULL;
    }




    size_t bytes_read = fread(source, sizeof(char), source_size, file);

    if (bytes_read != source_size)
    {
        fprintf(stderr, "ERROR: Failed to read complete source file.\n");

        if (fclose(file) != 0)
        {
            fprintf(stderr, "ERROR: Failed to close source file.\n");
        }

        free(source);
        return NULL;
    }
    source[source_size] = '\0';




    if (fclose(file) != 0)
    {
        fprintf(stderr, "ERROR: Failed to close source file.\n");
        free(source);
        return NULL;
    }

    return source;
}