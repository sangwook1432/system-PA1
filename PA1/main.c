    #include <unistd.h>
    #include <fcntl.h>
    #include <stdint.h>
    #include <stdio.h>
    #include"myheader.h"

    #define USER_INPUT_MAX 4096

    int main(int argc, const char* argv[]) {
        if (argc < 2) {
            const char* err_msg = "Please enter filename!\n";
            write(STDERR_FILENO, err_msg, strlen(err_msg));
            return 1;
        }
        const char* input_filename = argv[1];

        char user_input[USER_INPUT_MAX];
        
        while(1){
            memset(user_input,0,USER_INPUT_MAX);

            ssize_t bytes_read = read(STDIN_FILENO,user_input,USER_INPUT_MAX - 1);
            if(bytes_read <= 0){
                break;
            }

            user_input[strcspn(user_input,"\n")] = '\0';

            if(strcmp(user_input,"PA1EXIT") == 0) break;

            
            if(strchr(user_input,'"') != NULL){
                operation3(input_filename,user_input);
            }
            else if(strchr(user_input,'*') != NULL){
                operation4(input_filename,user_input);
            }
            else if(strchr(user_input,' ') != NULL){
                operation2(input_filename,user_input);
            }
            else{
                operation1(input_filename,user_input);
            }
        }

        return 0;
    }
