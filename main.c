#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/errno.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAXLINE 4096 /* max line length */
#define MAX_ANSWER 10
const char *const FILENAMES[] = {"bike", "cats", "cow", "dog", "leaf", "moose", "plane", "ufo"};

int are_you_sure(char *c) {
    char buf[3];
    printf("Are you sure you want to run \"%s\"?\n", c);
    fgets(buf, 3, stdin);
    if (buf[strlen(buf) - 1] == '\n')
        buf[strlen(buf) -  1] = 0;
    if (strcmp(buf, "ok") != 0 ){
        return 1;
    }
    return 0;
}

void display_captcha(const char* directory_path, const char* filename) {
    char full_path[512];
    FILE *file;
    char buffer[256];

    snprintf(full_path, sizeof(full_path), "%s/%s", directory_path, filename);

    file = fopen(full_path, "r");
    if (file == NULL) {
        perror("no caption, no love");
        return;
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    fclose(file);
}

int main(void) {
    int x = 0, y = 0, status;
    pid_t pid;
    printf("Welcome to WelpSH, the source of many welps.\n");
    char buf[MAXLINE], answer[MAX_ANSWER];
    srand(time(NULL));
    printf("welp> ");
    while (fgets(buf, MAXLINE, stdin)) {
        if (buf[strlen(buf) - 1] == '\n')
            buf[strlen(buf) -  1] = 0;

        if (are_you_sure(buf) != 0) {
            printf("welp> ");
            continue;
        }

        printf("Are you a hoo-man?\n");
        x = rand()%100;
        y = rand()%100;
        printf("Compute the sum of %d and %d\n", x, y);
        int z;
        scanf("%d", &z);
        getchar();
        if (x+y != z) {
            fprintf(stderr, "EACCESS %s\n", strerror(EACCES));
        }

        // reuse int var
        x = rand() % strlen(FILENAMES);
        display_captcha("/Users/georgianaturcsanyi/CLionProjects/welpsh/captchas", FILENAMES[x]);
        printf("\n What is the above: ");
        fgets(answer, MAX_ANSWER, stdin);
        if (answer[strlen(answer) - 1] == '\n')
            answer[strlen(answer) -  1] = 0;
        if (strcmp(answer, FILENAMES[x])) {
            fprintf(stderr, "EACCESS %s\n", strerror(EACCES));
        }

        if ((pid = fork()) <0) {
            printf("no forks given");
        } else if (pid == 0) {
            execlp(buf, buf, (char *) 0);
            printf("couldn't execute: %s", buf);
            exit(127);
        }

        if ((pid == waitpid(pid, &status, 0)) < 0)
            printf("waitpid err");
        printf("welp> ");
    };
    return 0;
}