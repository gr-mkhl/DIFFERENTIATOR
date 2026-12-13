#include <tools.h>

void SetFileName( file_data_t* file, const char* filename )
{
    assert(file);
    assert(filename);

    char* set_file_status = strcpy(file->filename, filename);
    assert(set_file_status);

    return;
}

char* PrepareBuffer( file_data_t* file )
{
    assert(file);

    struct stat my_file = {};

    int stat_status = stat(file->filename, &my_file);
    if (stat_status == -1)
        return NULL;

    file->file_size = my_file.st_size;

    file->buffer = (char*) calloc((size_t)(file->file_size + 1), sizeof(char));
    if (file->buffer == NULL)
        return NULL;

    file->buffer[file->file_size] = '\0';

    return file->buffer;
}

int ReadFromFile( file_data_t* file )
{
    if (file == NULL)
        return -1;

    file->file_stream = open(file->filename, O_RDONLY);
    if (file->file_stream == -1)
        return -1;

    file->text_size = read(file->file_stream, file->buffer, (size_t)file->file_size);
    if (file->text_size <= 0)
        return -1;

    int close_status = close(file->file_stream);
    if (close_status == -1)
        return -1;

    file->buffer[file->text_size] = '\0';

    return 0;
}

void CleanBuffer()
{
    int n = 0;

    while ((n = getchar()) != '\n' && n != EOF)
        continue;
    return;
}

#define EPS 1E-8

int CompareDoubles( const double a, const double b )
{
    if (isnan(a) == 1 || isnan(b) == 1)
        return UNDEF;
    if ((a - b) > EPS)
        return MORE;
    else if ((a - b) < -EPS)
        return LESS;
    else if ((a - b) < EPS)
        return EQUAL;
    return UNDEF;
}

int IsZero( const double a )
{
    return CompareDoubles(a, 0) == EQUAL;
}

unsigned int factorial( unsigned int n )
{
    unsigned int i = 1;

    for (unsigned int j = 1; j <= n; j++)
    {
        i *= j;
    }

    return i;
}
