# Sources et références — Projet d’algorithmes pour la compilation

Document de travail pour préparer le rapport. **Ne conserver dans la bibliographie finale que les sources réellement consultées et utilisées.** Ajouter la date de consultation et, pour tout code réutilisé, son auteur et sa licence.

## 1. Sujet du projet

- Devan SOHIER, *Projet d’Algorithmes pour la compilation*, 2025–2026.
- Fichier local : `Projet_Compil_2026.pdf`.
- Utilité : définitions de `Premier`, `Suivant` et `Prediction` (page 1), formats des fichiers et conditions de rendu (pages 1–2), notation, sources, plagiat et utilisation de l’IA (page 3).

## 2. Langage C et fonctions utilisées

### Norme C

- ISO/IEC 9899:2011, *Information technology — Programming languages — C* (C11).
- Avant-projet final N1570 librement accessible :  
  https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
- Repères utiles :
  - section 7.22.3.3 : `free` ;
  - section 7.22.3.4 : `malloc` ;
  - section 7.22.3.5 : `realloc` ;
  - section 7.24.2.1 : `memcpy`.
- Utilité pour le projet : allocation, agrandissement et libération des tableaux ; copie d’éléments de taille quelconque dans une structure générique.

### Documentation cppreference

| Fonction | Utilité dans le projet | Référence |
|---|---|---|
| `malloc` | Allouer un tableau ou une structure | https://en.cppreference.com/c/memory/malloc |
| `realloc` | Agrandir un tableau en conservant son contenu | https://en.cppreference.com/c/memory/realloc |
| `free` | Libérer une allocation | https://en.cppreference.com/c/memory/free |
| `memcpy` | Copier `elem_size` octets pour un élément générique | https://en.cppreference.com/c/string/byte/memcpy |

`cppreference` est une documentation secondaire pratique ; en cas de doute, la norme C fait foi. `memcpy` ne doit pas être utilisé lorsque les zones source et destination se chevauchent.

### Reader : flux, lignes et analyse du fichier

- **Flux et ouverture du fichier** : `FILE`, `fopen(filename, "r")` et `fclose` sont documentés ici :  
  https://en.cppreference.com/c/io/fopen  
  https://en.cppreference.com/c/io/fclose  
  `fopen` retourne `NULL` en cas d’échec ; `fclose` doit être appelé sur tous les chemins qui ont ouvert le flux.
- **Lecture caractère par caractère** : `fgetc` retourne un `int`, soit le caractère lu, soit `EOF`. C’est pourquoi le reader stocke son résultat dans `int c` et non dans un `char` :  
  https://en.cppreference.com/c/io/fgetc
- **Fin de fichier et erreur de lecture** : `EOF` peut signaler la fin du fichier ou une erreur ; `ferror` permet de distinguer ce second cas :  
  https://en.cppreference.com/c/io/ferror
- **Diagnostic des erreurs** : `perror` affiche un message associé à l’erreur système, tandis que `fprintf(stderr, ...)` sert aux erreurs de format ou de grammaire :  
  https://en.cppreference.com/c/io/perror
- **Longueur d’une production** : `strlen` compte les caractères avant le `'\0'` final et retourne un `size_t`. Le reader le convertit en `int` ; pour de très longues entrées, cette conversion et ses limites doivent être discutées :  
  https://en.cppreference.com/c/string/byte/strlen
- **Tableaux dynamiques** : la ligne lue et le tableau de règles utilisent `malloc`, `realloc` et `free` ; leurs références sont regroupées dans la section 2.
- **Lecture de lignes sans dépendance POSIX** : le reader utilise `fgetc` et un buffer agrandi avec `realloc`, plutôt que `getline`, qui est une interface POSIX. Il retire `'\n'`, accepte un `'\r'` précédant ce retour à la ligne (CRLF), puis ajoute le terminateur `'\0'`.
- **Format de la grammaire** : la référence est le sujet, page 1. Le membre gauche est un non-terminal ; dans une production, `$X` représente le non-terminal `X`, tandis qu’un caractère sans `$` représente un terminal. Une production vide a `right_len == 0`.

Citation à adapter après consultation :

> cppreference, « fopen », « fclose », « fgetc », « ferror », « perror » et « strlen », URL ci-dessus, consulté le [date] ; Devan Sohier, *Projet d’Algorithmes pour la compilation*, page 1 pour le format de la grammaire.

## 3. Piste sur les stacks génériques

- Stack Overflow, discussion « Void-pointers in generic stack implementation (Plain C) » :  
  https://stackoverflow.com/questions/10044184/void-pointers-in-generic-stack-implementation-plain-c
- Utilité possible : comprendre le rôle de `void *`, de la taille d’un élément et de `memcpy` dans une structure générique.
- Précaution : il s’agit d’une source communautaire. La citer uniquement si elle a réellement été consultée et utilisée, vérifier la licence du code éventuel, et ne pas recopier une implémentation sans attribution ni adaptation.

## 4. Points techniques à documenter dans le rapport

Ces notes concernent une implémentation originale à écrire et à comprendre, pas un code à copier :

- représentation choisie : tableau contigu `void *data`, taille `elem_size`, nombre d’éléments `len` et `capacity` ;
- `elem_size` est une taille en octets obtenue avec `sizeof` ; `len` et `capacity` comptent des éléments ;
- `push` : agrandir avec `realloc` si nécessaire, puis copier à l’adresse `(char *)data + len * elem_size` avec `memcpy` ;
- `pop` et `peek` : traiter explicitement le cas d’une pile vide ;
- une stack ainsi paramétrée contient un seul type d’élément ; mélanger `rule` et `symbol` demande une union avec un tag de type ;
- copier une `rule` copie son pointeur `right_member` sans copier la production pointée : le reader reste propriétaire de cette mémoire ;
- pour remplacer la récursion, une frame peut contenir `rule_index`, `symbol_index` et l’état temporaire nécessaire pour reprendre le calcul.

## 5. Règles du sujet à respecter

D’après le sujet, page 3 :

- les sources bien référencées sont encouragées ;
- le plagiat, c’est-à-dire s’attribuer le travail d’un autre en l’utilisant sans le mentionner et sans le modifier substantiellement, est proscrit pour le rapport et le code ;
- l’utilisation de l’IA doit être déclarée explicitement et visiblement dans le rapport, avec une explication de ce qui a été fait avec son aide ;
- la compréhension sera vérifiée à l’oral : chaque élément présenté doit pouvoir être expliqué.

Le projet est individuel. Chaque fichier source doit contenir le nom de ses auteurs, ne doit pas utiliser de bibliothèques externes non standard et doit compiler avec GCC ou Clang (page 2).

## 6. Formes de citation à adapter

### Norme C

> ISO/IEC 9899:2011, *Information technology — Programming languages — C*, sections 7.22.3 et 7.24.2.1. Avant-projet N1570 : https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf.

### Documentation Web

> cppreference, « [nom de la fonction] », [URL], consulté le [date].

### Source communautaire

> Stack Overflow, « Void-pointers in generic stack implementation (Plain C) », https://stackoverflow.com/questions/10044184/void-pointers-in-generic-stack-implementation-plain-c, consulté le [date].

### Sujet du projet

> Devan Sohier, *Projet d’Algorithmes pour la compilation*, 2025–2026, `Projet_Compil_2026.pdf`, pages [à préciser].

---

**Rappel :** ce fichier est une aide à la bibliographie, pas une bibliographie à recopier aveuglément. Ajouter uniquement les références effectivement utilisées et déclarer dans le rapport les aides reçues, y compris l’aide de l’IA lorsqu’elle a été utilisée.
