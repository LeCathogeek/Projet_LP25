# Projet LP25 : Notre propre serveur FTP

# 1) Membres de l'équipe

Ce projet de l'UE LP25 de l'UTBM a été réalisé par :
- Nicolas Boutan--Heurtebise-Chretien (partie network)
- Olivier Copijn (partie server)
- Antoine Molle (partie transfer et compress)
- Étienne Pacault (partie client et ui)

# 2) Les différentes bibliothèques utilisées

Le code de ce projet nécessite certaines bibliothèques particulières en plus des bibliothèques standard.
Notamment : 
- ncurses (partie client, gestion de l'affichage)
- zlib (partie transfert, pour la compression des fichiers envoyés) 

# 3) Compilation du projet

Afin de compiler le projet, veuillez cloner le répertoire sur votre machine : 
<br />
<code>git clone https://github.com/LeCathogeek/Projet_LP25.git</code>
<br />
<br />
Ensuite, veuillez vous placer dans le répertoire cloné : 
<br />
<code>cd Projet_LP25</code>
<br />
<br />
Pour finir, lancez la compilation du projet en appelant la commande make ainsi que l'appel de clean pour nettoyer le répertoire de sortie : 
<br />
<code>make && make clean</code>
<br />
<br/>
Votre projet est désormais compilé.

# 4) Utilisation des logiciels

<h2>Utilisation du client : </h2>
<br/>
<p>Usage : ftp_client -s SERVEUR [options]
<br/>
-h, --help              Affiche cette aide
<br/>
-s, --server ADRESSE    Adresse IP ou nom DNS du serveur
<br/>
-P, --port PORT         Port TCP (défaut : 2121)
<br/>
-p, --password MOT_DE_PASSE
<br/>
-f, --source CHEMIN     Chemin local ou élément distant selon l'action
<br/>
-u, --upload            Envoi brut
<br/>
-z, --compress          Envoi compressé
<br/>
-d, --download          Téléchargement
<br/>
-r, --remove            Suppression côté serveur
<br/>
-i, --interactive       Lance le mode interactif</p>

# 5) Le protocole utilisé

Aucune information sur le protocole utilisé n'est disponible pour l'instant.
