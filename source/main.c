#include <Windows.h>
#include <stdio.h>

typedef unsigned char b32;
#define true 1
#define false 0

typedef unsigned long long u64;

typedef struct
{
    const char* buffer;
    u64 length;
}
String;

#define STR(string) ((String) { string, sizeof(string) - 1 })

static u64 string_length(const char* string)
{
    u64 i = 0;

    while (string[i] != '\0')
    {
        i++;
    }

    return i;
}

static b32 string_compare(const char* string_1, const char* string_2)
{
    if (string_length(string_1) != string_length(string_2))
    {
        return false;
    }

    u64 i = 0;

    while (string_1[i] != '\0')
    {
        if (string_1[i] != string_2[i])
        {
            return false;
        }

        i++;
    }

    return true;
}

typedef struct
{
    char* buffer;
    u64 length;
}
String_Builder;

static void string_builder_push(String_Builder* string_builder, String* string)
{
    u64 new_length = string_builder->length + string->length;
    char* new_buffer = malloc(new_length); // TODO(Miyuru): Replace 'malloc' with 'VirtualAlloc'.

    for (u64 i = 0; i < string_builder->length; i++)
    {
        new_buffer[i] = string_builder->buffer[i];
    }

    for (u64 i = 0; i < string->length; i++)
    {
        new_buffer[string_builder->length + i] = string->buffer[i];
    }

    string_builder->buffer = new_buffer;
    string_builder->length = new_length;
}

int main(int argc, char** argv)
{
    String hello = STR("Hello");

    String_Builder builder = {0};
    string_builder_push(&builder, &hello);
    string_builder_push(&builder, &hello);
    string_builder_push(&builder, &hello);

    return 0;

    printf("%s\n===\n", argv[1]);

    if (string_compare(argv[1], "debug"))
    {
        printf("DEBUG\n");
    }

    STARTUPINFO startup_info = { sizeof(startup_info) };
    PROCESS_INFORMATION process_information = {0};

    char* command = "cl /Zi /nologo ..\\input_source\\main.c /Fe:Input_Build.exe";

    CreateProcessA(NULL, command, NULL, NULL, FALSE, 0, NULL, NULL, &startup_info, &process_information);

    return 0;
}
