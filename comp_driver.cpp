#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>

char name_flag[] = "-o";
char bic[] = "gcc";
char preproc_flag_one[] = "-E";
char preproc_flag_two[] = "-P";
char compile_flag[] = "-S";
char tempname_one[] = "temp.i";
char tempname_two[] = "temp.s";
const std::string usage = "usage: program input_filename output_filename\n";

int call_compiler(char* input) {
    char* args[] = {bic, compile_flag, tempname_one, nullptr};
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
                return -1;
            }

            std::cout << "Parent.\nChild pid = " << pid << std::endl;
    }
    return 0;
}

int main(int argc, char** argv) {
    if(argc != 3) {
        std::cout << usage;
        return 1;
    }
    char* args[] = {
        bic, preproc_flag_one, preproc_flag_two, argv[1], name_flag,
        tempname_one, nullptr
    };
    char* asm_args[] = {
        bic, tempname_two, name_flag, argv[2], nullptr
    };
    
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
                return -1;
            }
            call_compiler(tempname_one);
            remove(tempname_one);

            pid = fork();
            switch(pid) {
                case -1:
                    return -1;
                    break;
                case 0:
                    execvp("gcc", asm_args);
                    break;
                default:
                    result = wait(&placeholder);
                    remove(tempname_two);
            }
    }
    
    return 0;
}
