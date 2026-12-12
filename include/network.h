#ifndef LP25_NETWORK_H
#define LP25_NETWORK_H


#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netdb.h>

/**
 * @brief Connecte le client au serveur TCP.
 * @param host Adresse IP ou nom du serveur.
 * @param port Port du serveur.
 * @return Socket connectée ou -1 en cas d'erreur.
 */
int net_connect(const char *host, const char *port);

/**
 * @brief Crée une socket serveur et la met en écoute.
 * @param port Port d'écoute du serveur.
 * @return Socket d'écoute ou -1 en cas d'erreur.
 */
int net_listen(const char *port);

/**
 * @brief Accepte la connexion d'un client.
 * @param server_fd Socket d'écoute du serveur.
 * @return Socket du client ou -1 en cas d'erreur.
 */
int net_accept(int server_fd);

/**
 * @brief Envoie toutes les données d'un tampon.
 * @param fd Socket utilisée.
 * @param buffer Données à envoyer.
 * @param size Nombre d'octets à envoyer.
 * @return 0 en cas de succès, -1 en cas d'erreur.
 */
int send_all(int fd, const void *buffer, size_t size);

/**
 * @brief Reçoit un nombre précis d'octets.
 * @param fd Socket utilisée.
 * @param buffer Tampon de réception.
 * @param size Nombre d'octets à recevoir.
 * @return 0 en cas de succès, -1 en cas d'erreur
 * ou de déconnexion prématurée.
 */
int recv_all(int fd, void *buffer, size_t size);

/**
 * @brief Reçoit une ligne terminée par un retour à la ligne.
 * @param fd Socket utilisée.
 * @param buffer Tampon de réception.
 * @param size Capacité du tampon.
 * @return Nombre d'octets lus, 0 si déconnexion
 * ou -1 en cas d'erreur.
 */
ssize_t recv_line(int fd, char *buffer, size_t size);

/**
 * @brief Ferme une socket.
 * @param fd Socket à fermer.
 * @return 0 en cas de succès, -1 en cas d'erreur.
 */
int net_close(int fd);

#endif
