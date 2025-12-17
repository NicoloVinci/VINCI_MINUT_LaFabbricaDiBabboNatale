#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <sys/wait.h>

int main(void) {
    int fileDescriptor[2];
    if (pipe(fileDescriptor) == -1) {
        perror("pipe");
        exit(-1);
    }

    pid_t christmas;
    if ((christmas = fork()) == -1) {
        perror("fork");
        exit(-2);
    }
    if (christmas == 0) {
        close(fileDescriptor[1]);
        int giftsReceived;
        read(fileDescriptor[0], &giftsReceived, sizeof(giftsReceived));
        double packages = giftsReceived / 3.0;
        printf("\nElfo: Servono %d scatole per %d regali.", (int)ceil(packages), giftsReceived);
        close(fileDescriptor[0]);
    } else {
        close(fileDescriptor[0]);
        int gifts;
        printf("Babbo Natale: Inserisci il numero di regali da preparare.\n");
        scanf("%d", &gifts);
        write(fileDescriptor[1], &gifts, sizeof(gifts));
        close(fileDescriptor[1]);
        wait(NULL);
    }
    return 0;
}