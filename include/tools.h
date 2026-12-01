#ifndef _TOOLS_H_
#define _TOOLS_H_

#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

struct file_data_t
{
    int file_stream;
    long file_size;
    ssize_t text_size;
    char* buffer;
    char filename[200];
};

void SetFileName( file_data_t* file, const char* filename );
char* PrepareBuffer( file_data_t* file );
int ReadFromFile( file_data_t* file );

#endif
