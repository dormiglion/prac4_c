#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int argc;
char *argv[2];

int main (int argc, char *argv[])
{
    int fd;
    
    // проверка на флаг -a = append
    if (argc > 1 && strcmp(argv[1], "-a") == 0) {
        // добавление в конец файла
        fd = open(argv[2], O_CREAT | O_WRONLY | O_APPEND, 0644);
        dup2(fd, 1);
        close(fd);
        execvp(argv[3], &argv[3]);
    } else {
        // перезапись в файл
        fd = open(argv[1], O_CREAT | O_WRONLY | O_TRUNC, 0644);
        dup2(fd, 1);
        close(fd);
        execvp(argv[2], &argv[2]);
    }
    perror("main");
}
