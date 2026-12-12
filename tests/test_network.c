#include "../include/network.h"

int main(void) {
    int server_fd;
    int client_fd;
    char buffer[256];

    server_fd = net_listen("2121");

    if (server_fd == -1) {
        perror("Erreur serveur");
        return 1;
    }

    printf("Serveur en attente de connexion...\n");

    client_fd = net_accept(server_fd);

    if (client_fd == -1) {
        perror("Erreur connexion");
        net_close(server_fd);
        return 1;
    }

    printf("Client connecté !\n");

    if (recv_line(client_fd, buffer, sizeof(buffer)) > 0) {
        printf("Message reçu : %s", buffer);

        if (send_all(client_fd, buffer, strlen(buffer)) == -1) {
            perror("Erreur envoi");
        }
    }

    net_close(client_fd);
    net_close(server_fd);

    return 0;
}