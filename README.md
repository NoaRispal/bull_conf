# Environnement de développement Portails4

Ce dossier contient un environnement de développement **prêt à l'emploi** pour travailler sur [Portails4](https://github.com/BullSequana/portails4) 
(une implémentation de l'interface réseau Portals 4.3, écrite en C).

Il tourne dans un **conteneur Docker** identique pour tout le monde. 
Vous n'avez rien à installer d'autre que Docker. Le conteneur contient :

- Ubuntu 26.04
- Le compilateur **gcc 15**, avec **Meson**, **Ninja** (les outils de compilation du projet) et d'autres paquets utiles ...
- Le code source du TP, ainsi que les libs et binaires dont vous aurez besoin

**Votre travail est sauvegardé** : ce workspace est monté entièrement dans le conteneur.
Vous pouvez supprimer ou reconstruire le conteneur sans rien perdre.

Il y a **deux façons** de l'utiliser. Choisissez-en une seule pour commencer :

- Méthode A : VS Code
- Méthode B : terminal seul

Les deux méthodes utilisent le même dossier et peuvent être alternées sans perte de données,
mais **pas en même temps**.

---

## Sommaire

1. [Étape 1 : installer Docker](#étape-1--installer-docker)
2. [Étape 2 : mise en place](#étape-2--mise-en-place)
3. [Méthode A : avec VS Code](#méthode-a--avec-vs-code)
4. [Méthode B : sans VS Code](#méthode-b--sans-vs-code)
5. [Vérifier que tout fonctionne](#vérifier-que-tout-fonctionne)
6. [Compiler et lancer le projet](#compiler-et-lancer-le-projet)
7. [Utilisation au quotidien](#utilisation-au-quotidien)
8. [Personnaliser le logo d'accueil](#personnaliser-le-logo-daccueil)
9. [Tout recommencer de zéro](#tout-recommencer-de-zéro)
10. [Problèmes fréquents](#problèmes-fréquents)

---

## Étape 1 : installer Docker

### Linux (Ubuntu, Debian, Fedora, etc.)

Ouvrez un terminal et lancez ces commandes, une par une :

```bash
curl -fsSL https://get.docker.com | sh
sudo usermod -aG docker $USER
```

Puis **fermez votre session et rouvrez-la** (ou redémarrez l'ordinateur). 
Cette étape est importante : sans elle, Docker répondra « permission denied ».

Sur Fedora ou une distribution qui ne démarre pas Docker automatiquement, ajoutez aussi :

```bash
sudo systemctl enable --now docker
```

### macOS

Installez **Docker Desktop** depuis https://www.docker.com/products/docker-desktop/ et lancez-le une fois.

### Windows

“May the odds be ever in your favor.”

### Vérifier l'installation (tous systèmes)

```bash
docker run --rm hello-world
```

Vous devez voir un message qui commence par « Hello from Docker! ». 
Si ce n'est pas le cas, consultez la section [Problèmes fréquents](#problèmes-fréquents) avant de continuer.

---

## Étape 2 : Mise en place

Après avoir téléchargé l'archive, effectuez la commande suivante :

```bash
tar -xzf ptl-ctf.tar.gz --one-top-level
```

Normalement, vous devriez vous retrouvez avec un dossier nommé `ptl-ctf`.
Placez-vous dedans :

```bash
cd ./ptl-ctf
```

Vérifiez son contenu avec :

```bash
ls -la
```

Vous devez retrouver exactement ces fichiers :

```
 container
 infrastructure
 ptl
 subprojects
 Makefile
 meson.build
 meson_options.txt
󰂺 README.md
 sujet-ctf.pdf
```

---

## Méthode A : avec VS Code

### Préparation (une seule fois)

1. Installez [Visual Studio Code](https://code.visualstudio.com/).
2. Dans VS Code, ouvrez l'onglet **Extensions** (`Ctrl+Shift+X`), cherchez **Dev Containers** (éditeur : Microsoft, identifiant `ms-vscode-remote.remote-containers`) et installez-la.

### Démarrage

1. Dans un terminal, placez-vous dans le dossier de l'environnement, puis ouvrez-le dans VS Code :
   ```bash
   cd /chemin/vers/ptl-ctf
   code .
   ```
2. Si VS Code propose une fenêtre « Reopen in Container » en bas à droite, cliquez dessus. Sinon, appuyez sur `F1` (ou `Ctrl+Shift+P`), tapez **Dev Containers: Reopen in Container** et validez.
3. **Attendez.** Le premier démarrage est long (plusieurs minutes) : VS Code construit l'image, démarre le conteneur, clone Portails4 et le compile. Cliquez sur « show log » en bas à droite si vous voulez suivre l'avancement. Ne fermez pas la fenêtre pendant ce temps.
4. Quand c'est terminé, le coin inférieur gauche de VS Code affiche **« Dev Container: portails4 »**.
5. Ouvrez un terminal : menu **Terminal → New Terminal** (ou `` Ctrl+` ``). L'écran d'accueil fastfetch s'affiche.

> Si le terminal s'est ouvert **avant** la fin du démarrage, fastfetch peut ne pas s'afficher. Fermez ce terminal (icône poubelle) et ouvrez-en un nouveau.

Le projet est visible dans l'explorateur de fichiers de VS Code, dans le dossier `ptl-ctf/`.

### Reprendre plus tard

Rouvrez simplement le dossier dans VS Code (`code .`) et cliquez sur « Reopen in Container ».

### Revenir à un VS Code normal (hors conteneur)

`F1` → **Dev Containers: Reopen Folder Locally**.

### Reconstruire après une modification du Dockerfile

`F1` → **Dev Containers: Rebuild Container**.

---

## Méthode B : sans VS Code

Cette méthode n'a besoin que de Docker et d'un terminal. Un script, `run.sh`, fait tout à votre place.

### Démarrage

```bash
cd /chemin/vers/ptl-ctf
chmod +x ./container/run.sh
./container/run.sh
```

Au **premier lancement**, le script :

1. construit l'image Docker (plusieurs minutes, soyez patient) ;
2. crée le conteneur ;
3. vous ouvre un terminal **dans** le conteneur, avec l'écran d'accueil fastfetch.

Aux lancements suivants, le conteneur est simplement redémarré et le terminal s'ouvre tout de suite.

Vous savez que vous êtes dans le conteneur quand votre invite de commande ressemble à :

```
ubuntu@a1b2c3d4e5f6:~/ptl-ctf$
```

### Où éditer le code ?

Le dossier `ptl-ctf/` est partagé : tout ce que vous modifiez dedans depuis votre ordinateur (avec votre éditeur habituel) est immédiatement visible dans le conteneur, et inversement. Éditez donc vos fichiers sur votre ordinateur, et **compilez et lancez dans le terminal du conteneur**.

### Quitter

Tapez `exit` (ou `Ctrl+D`) dans le terminal du conteneur. Le conteneur reste actif en arrière-plan. Pour l'arrêter complètement :

```bash
docker stop portails4
```

### Variante : le CLI devcontainer (optionnel)

Si vous avez [Node.js](https://nodejs.org/) installé, vous pouvez utiliser l'outil officiel à la place de `run.sh`. Il lit exactement la même configuration que VS Code :

```bash
npm install -g @devcontainers/cli     # une seule fois
cd /chemin/vers/le/dossier
devcontainer up --workspace-folder .
devcontainer exec --workspace-folder . bash
```

---

## Compiler et lancer le projet

Tout se fait **dans le terminal du conteneur**.
Votre point d'entrée est le `Makefile`, tout se passe avec lui.
Si vous avez un doute, ou que vous avez besoin d'un rappel, vous pouvez faire :

```bash
make help
```

### S'enregistrer (une seule fois)

```bash
make register email=<votre_email>
```

### Compiler

```bash
make compile
```

Cette commande s'occupe automatiquement du setup et de la compilation

### Lancer un challenge

```bash
make run idx=<0..10>
```

Cette commande s'occupe de compiler et de lancer le challenge

### Nettoyer

```bash
make clean
```

### Faire les challenges

Les bases de code pour les challenges sont fournies dans : `ptl/student/challenges/`.
Dans le cadre de ce TP, vous n'avez que ces fichiers à modifier.

---

## Tout recommencer de zéro

À utiliser si l'environnement est cassé ou après une modification du `Dockerfile`. 
**Vos fichiers dans `ptl-ctf/` ne sont pas touchés.**

### Méthode A (VS Code)

`F1` → **Dev Containers: Rebuild Container Without Cache**.

### Méthode B (terminal)

```bash
docker rm -f portails4
docker rmi portails4-dev
cd /chemin/vers/le/dossier
./container/run.sh
```

---

## Problèmes fréquents

### `docker: permission denied` ou `Cannot connect to the Docker daemon`

- **Linux** : vous n'avez pas fait `sudo usermod -aG docker $USER` ou vous n'avez pas rouvert votre session. Faites-le, puis fermez et rouvrez votre session. Vérifiez aussi que Docker tourne : `sudo systemctl start docker`.
- **Windows / macOS** : Docker Desktop n'est pas lancé. Démarrez-le et attendez qu'il soit prêt.

### `bash: .devcontainer/post-create.sh: No such file or directory`

Le conteneur ne voit pas le bon dossier. Les deux causes habituelles :

1. Vous avez lancé la commande depuis un dossier **parent** ou **différent** de `ptl-ctf/`.
2. Le fichier n'existe pas ou porte un autre nom. Revoyez l'[étape 2](#étape-2--vérifier-le-dossier).

Après correction, supprimez l'ancien conteneur (`docker rm -f portails4`) avant de relancer, car un conteneur existant garde son ancien montage.

### Dossier vide dans le conteneur, ou `Permission denied` sur les fichiers (Fedora, RHEL, CentOS)

C'est SELinux qui bloque l'accès au dossier. La configuration fournie le désactive pour le conteneur (`--security-opt label=disable`, déjà présent dans `devcontainer.json` et `run.sh`). Si vous avez modifié ces fichiers, vérifiez que cette option y figure toujours.

### `unknown user ubuntu` pendant la construction

Ajoutez cette ligne dans `container/.devcontainer/Dockerfile`, juste avant la ligne `ENV CC=…`, puis reconstruisez :

```dockerfile
RUN useradd -m -s /bin/bash -u 1000 ubuntu
```

### `Unable to locate package fastfetch`

Le paquet n'est pas disponible dans les dépôts de votre image. Retirez `fastfetch` de la liste du `Dockerfile` et installez-le depuis les « releases » du projet fastfetch-cli/fastfetch sur GitHub (fichier `.deb`, avec `dpkg -i`).

### fastfetch ne s'affiche pas à l'ouverture du terminal

Ouvrez un **nouveau** terminal : un terminal ouvert pendant la préparation du conteneur n'a pas lu la configuration. Si ça ne marche toujours pas, lancez dans le conteneur `bash .devcontainer/post-create.sh` puis rouvrez un terminal.

### Fichiers créés par le conteneur qui m'appartiennent pas (Linux)

L'utilisateur du conteneur a l'identifiant 1000. Si le vôtre est différent (vérifiez avec `id -u`), préférez la **méthode A** (VS Code), qui ajuste cet identifiant automatiquement, ou le CLI devcontainer.

### Tout est très lent (Windows)

Votre dossier est sous `C:\`. Déplacez-le dans le système de fichiers de WSL (par exemple `~/containeur` depuis le terminal Ubuntu) et recommencez.

### Je veux une autre version de gcc

Dans `container/.devcontainer/devcontainer.json`, changez `"GCC_VERSION": "15"` (versions 11 à 15 disponibles sur Ubuntu 26.04), puis reconstruisez l'environnement (voir [Tout recommencer de zéro](#tout-recommencer-de-zéro)). Avec la méthode B, utilisez `GCC_VERSION=14 ./run.sh` après avoir supprimé l'ancienne image (`docker rmi portails4-dev`).

### Une erreur que je ne comprends pas

Copiez la **commande exacte** que vous avez tapée et **tout le message d'erreur**, puis envoyez-les à l'enseignant avec le résultat de ces deux commandes :

```bash
pwd
ls -la
```
