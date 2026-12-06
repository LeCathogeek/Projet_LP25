#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <getopt.h>
#include "client.h"
#include "network.h"
#include "server.h"
#include "transfer.h"

int main(int argc, char **argv) {
  char server_adress[15];
  char port[5] = "2121";
  char password[32];
  static const struct option long_options[] = {
    {"help",    no_argument,       NULL, 'h'},
    {"server",  required_argument, NULL, 's'},
    {"port", optional_argument,       NULL, 'P'},
    {"password", optional_argument,       NULL, 'p'},
    {"source", no_argument,       NULL, 'f'},
    {"upload", no_argument,       NULL, 'u'},
    {"compress", no_argument,       NULL, 'z'},
    {"download", no_argument,       NULL, 'd'},
    {"remove", no_argument,       NULL, 'r'},
    {"interactive", no_argument,       NULL, 'i'},
    {NULL,      0,                 NULL,  0 }
  };
  int opt;
  while ((opt = getopt_long(argc, argv, "hs:P::p::fuzdri", long_options, NULL)) != -1) {
    switch (opt) {
      case 'h':
        printf("Usage : %s [-h] [-s adresse du serveur] [-P port TCP a utiliser] [-f]\n", argv[0]);
        return 0;
      case 's':
        strcpy(server_adress, optarg);
        printf("Adresse IP du serveur choisie : %s\n", optarg);
        break;
      case 'P':
        strcpy(port, optarg);
        printf("Port TCP choisi : %s\n", optarg);
        break;
      case 'p':
        strcpy(password, optarg);
        if (strcmp(password, "") == 0) {
          printf("Le mot de passe est manquant. Il vous sera demande interactivement.\n");
        }
        break;
      case 'f':
        printf("Mode verbeux activé\n");
        break;
      case 'u':
        printf("Mode verbeux activé\n");
        break;
      case 'z':
        printf("Mode verbeux activé\n");
        break;
      case 'd':
        printf("Mode verbeux activé\n");
        break;
      case 'r':
        printf("Mode verbeux activé\n");
        break;
      case 'i':
        printf("Mode verbeux activé\n");
        break;
      case '?':
        printf("Erreur lors de la recuperation des arguments.\n");
        return 1;
    }
  }
  return 0;
}
