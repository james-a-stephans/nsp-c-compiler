#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <getopt.h>
#include <sys/stat.h>
#include <ftw.h>

char name_flag[] = "-o";
char bic[] = "gcc";
char preproc_flag_one[] = "-E";
char preproc_flag_two[] = "-P";
char compile_flag[] = "-S";
char tempname_one[] = "temp.i";
char tempname_two[] = "temp.s";
const std::string usage = "usage: program input_filename [option]\n";
char short_opt_string[] = "S";

stat placehold_buf;

struct option lex_only;
struct option parse_only;
struct option code_only;

int call_compiler(char* args) {
    return 0;
}

void build_options() {
    lex_only.name = "lex";
    lex_only.has_arg = 0;
    lex_only.flag = NULL;
    lex_only.val = 1;

    parse_only.name = "parse";
    parse_only.has_arg = 0;
    parse_only.flag = NULL;
    parse_only.val = 2;

    code_only.name = "codegen";
    code_only.has_arg = 0;
    code_only.flag = NULL;
    code_only.val = 3;
}

int main(int argc, char** argv) {
    if(argc < 2 || argc > 3) {
        std::cout << usage;
        return 1;
    }

    char* source_file_path = argv[1];

    option long_opts[] = {lex_only, parse_only, code_only};

    int opt_res = getopt_long(argc, argv, short_opt_string, long_opts, nullptr);

    switch (opt_res) {
        case(-1):
            if(argc != 2) {
                std::cout << usage;
                return 1;
            }
            break;
        case('?'):
            std::cout << usage;
            return 1;
            break;
    }
    
    char* args[] = {
        bic, preproc_flag_one, preproc_flag_two, source_file_path, name_flag,
        tempname_one, nullptr
    };

    /**std::string output_filename = "";

    output_filename.push_back(argv[1][0]);

    for(int i = 1; argv[1][i] != '\0' && argv[1][i] != '.'; i++) {
        output_filename.push_back(argv[1][i]);
    }*/

    pid_t pid = fork();
    switch (pid) {
        case -1:
            return -1;
            break;
        case 0:
            execvp("gcc", args);
            break;
        default:
            int placeholder;
            int result = wait(&placeholder);

            if(result == -1) {
                if(stat(tempname_one, placehold_buf) == 0)
                    remove(tempname_one);
                return errno;
            }

            call_compiler(tempname_one);
            remove(tempname_one);
    } 

    return 0;
}
