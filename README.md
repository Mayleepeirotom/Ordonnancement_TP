# Allocations dynamiques

Attention ! Ce travail a été rendu en .tar mais il est disponible sur le grond sous le nom: tp1_a_rendre_Sarah_Maylee,  avec Denis MONNERAT, Sarah EL MCHANTEF et Maylee PEIRO TOMAS en collaborateurs. C'est bien plus lisible et agréable avec des liens etc.
<br>https://grond.iut-fbleau.fr/peirotom/tp1_a_rendre_Sarah_Maylee/

<br>dépôt : gitea@grond.iut-fbleau.fr:peirotom/tp1_a_rendre_Sarah_Maylee.git


Ce tp simule un petit **allocateur**. Il est possible de tester chacune des situations en consultant le dossier [src](src), la sortie de chaque éxécution est mise dans le README.md.
<br><br>
Au démarrage, on alloue 800 octets et on les organise en 5 blocs de 80 et 1 bloc de 400, tous marqués libres (flags = 0). Chaque en-tête stocke la taille sur un multiple de 8, avec 3 bits de poids faible réservés aux flags.
On arrondit la taille demandée au multiple de 8 et on ajoute 8 octets pour l’en-tête : length = arrondi_à_8(n) + 8.
<br>On parcourt les blocs de gauche à droite et on choisit le premier bloc libre dont la taille size ≥ length.
<br>Pour marquer le bloc pris, on met le bit 0 des flags : header = size | 0b001, puis on retourne block_ptr + 8 (après l’en-tête). 


## [EX1](src/EX1) Différents cas de tests :

Pour effectuer les tests, la fonction **mem_show_heap** nous est indispensable car elle nous affiche directement en sortie les informations dont nous avons besoin. 
<br>

### [Test 1](src/EX1/test1)

Premièrement, vérifions que nous pouvons allouer successivement 6 blocs de petite taille (ici 42 octets).
<br><br>On créé (dans le [main](src/EX1/test1/main.c)) les pointeurs p, p2, p3, p4, p5 et p6 qui vont pointer vers le début des blocs alloués en mémoire (option avec boucle aussi possible à la fin du main.c en commentaire).
<br><br>La fonction **mem_alloc()** prend justement en paramètre l'espace qu'on veut y allouer en mémoire (ici 42 octets).

```
heap_base = 0x7bd77e3e3000
  block at 0x7bd77e3e3000: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3050: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e30a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e30f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7bd77e3e3320
allocated 42 bytes at 0x7bd77e3e3008
heap_base = 0x7bd77e3e3000
  block at 0x7bd77e3e3000: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3050: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e30a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e30f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7bd77e3e3320
allocated another 42 bytes at 0x7bd77e3e3058
heap_base = 0x7bd77e3e3000
  block at 0x7bd77e3e3000: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3050: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e30f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7bd77e3e3320
allocated 42 bytes at 0x7bd77e3e30a8
heap_base = 0x7bd77e3e3000
  block at 0x7bd77e3e3000: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3050: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30a0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7bd77e3e3320
allocated 42 bytes at 0x7bd77e3e30f8
heap_base = 0x7bd77e3e3000
  block at 0x7bd77e3e3000: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3050: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30a0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30f0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7bd77e3e3190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7bd77e3e3320
allocated 42 bytes at 0x7bd77e3e3148
heap_base = 0x7bd77e3e3000
  block at 0x7bd77e3e3000: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3050: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30a0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30f0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3140: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7bd77e3e3320
allocated 42 bytes at 0x7bd77e3e3198
heap_base = 0x7bd77e3e3000
  block at 0x7bd77e3e3000: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3050: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30a0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e30f0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3140: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x7bd77e3e3190: header=0x00000191 size= 400 flags=1 (taken)
heap_end = 0x7bd77e3e3320
```
Dans la sortie, tout indique que ça a fonctionné : initialement (premier paragraphe), tous les blocs sont vides (free à chaque ligne et tous les flags dans le header sont à 0). Cet affichage de l'état initial du tas va nous servir à s'assurer que tout va bien (que tout est vide) pour pouvoir commencer à allouer de la mémoire.
<br><br>
Dans le deuxième paragraphe, on voit que le premier bloc est occupé : la première ligne indique "taken" et le bit de poids faible (flag) du header est à 1.
<br><br>
Ainsi de suite, à chaque appel de mem_show_heap dans le main, on a un apperçu de l'état du tas. Dans le septième paragraphe, on voit que tous les blocs ont bien été utilisés. 
Il est donc possible d'allouer successivement 6 blocs de petite taille sans aucun problème.


## [Test 2](src/EX1/test2) : Essayer d'allouer un septième bloc

On créé dans le [main](src/EX1/test2/main.c) un pointeur p7 qui pointe vers une zone de même taille que les 6 précédents :

En examinant la sortie, on comprend que le septième bloc ne peut pas être alloué. On pourrait penser que la dernière partie du tas est assez grande (400 octets) pour y stocker un autre espace de 42 octets, or dans ce cas là, on n'utilise qu'une seule fois un bloc. 
<br>
La sixième allocation a déjà alloué la place disponible dans le dernier bloc du tas, bien que de l'espace soit perdu.
```
p7 = (nil)
heap_base = 0x795719ddf000
  block at 0x795719ddf000: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x795719ddf050: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x795719ddf0a0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x795719ddf0f0: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x795719ddf140: header=0x00000051 size=  80 flags=1 (taken)
  block at 0x795719ddf190: header=0x00000191 size= 400 flags=1 (taken)
heap_end = 0x795719ddf320
Observation: la 7e allocation a échoué. Hypothèse: plus de bloc libre disponible.
```

### [Test 3](src/EX1/test3) : Traitement des allocations selon leur taille

Pour vérifier que les tailles sont traitées correctement, on va se servir du fait que les 6 premiers blocs soient plus petits que le dernier (400 octets). On fait une allocation de 200 (car trop grand pour être stocké dans 80 octets) et on regarde si l'allocateur alloue directement la mémoire dans le bloc de 400 octets.
Consulter le [main](src/EX1/test3/main.c)


```
heap_base = 0x7b8d2ec5f000
  block at 0x7b8d2ec5f000: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f050: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f0a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f0f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7b8d2ec5f320
p200 = 0x7b8d2ec5f198 (allocation de 200 octets)
heap_base = 0x7b8d2ec5f000
  block at 0x7b8d2ec5f000: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f050: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f0a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f0f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x7b8d2ec5f190: header=0x00000191 size= 400 flags=1 (taken)
heap_end = 0x7b8d2ec5f320
```
Le deuxième paragraphe indique bien que la mémoire a été allouée dans le dernier bloc (celui de 400 octets). --> Test réussi.
### [Test Divers](src/EX1/testdivers/):

On a voulu essayer d'allouer 400 octets de mémoire dans le [main](src/EX1/testdivers/test1/main.c) (ce qui devrait nous renvoyer une erreur) pour voir si l'allocateur refuse l'opération  :


```
heap_base = 0x75c7c5942000
  block at 0x75c7c5942000: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c5942050: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c59420a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c59420f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c5942140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c5942190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x75c7c5942320
p400 = (nil) (allocation de 400 octets)
heap_base = 0x75c7c5942000
  block at 0x75c7c5942000: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c5942050: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c59420a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c59420f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c5942140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x75c7c5942190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x75c7c5942320


```

On voit que ça ne fonctionne pas : Puisque lors de l'appel à mem_alloc(400), la fonction arrondit la taille demandée à un multiple de 8, donc ici 400 reste 400, puis elle ajoute 8 octets pour le header ce qui fait un total de 408 octets. Comme la taille totale demandée (408) est supérieure à la taille du bloc libre (400), l’allocateur ne pourra pas satisfaire la demande et retournera NULL.

<br>

Autre cas que l'on voulait tester, on a voulu essayer d'allouer 392 octets de mémoire dans le [main](src/EX1/testdivers/test2/main.c): 

```
heap_base = 0x712aa284c000
  block at 0x712aa284c000: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c050: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c0a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c0f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x712aa284c320
p392 = 0x712aa284c198 (allocation de 392 octets)
heap_base = 0x712aa284c000
  block at 0x712aa284c000: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c050: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c0a0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c0f0: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c140: header=0x00000050 size=  80 flags=0 (free)
  block at 0x712aa284c190: header=0x00000191 size= 400 flags=1 (taken)
heap_end = 0x712aa284c320
```

Etant donné que notre allocateur ajoute un entete de 8 octets et aligne à 8, la taille maximale d'allocation est de 392 octets (qui seront biensûr stockés dans le dernier bloc de 400). 400-8=392, Donc une demande de 392 octets réussit et consomme tout le bloc de 400 octets.


## [EX2](src/EX2) : Détails de la fragmentation interne :
La fragmentation interne correspond à l’espace perdu à l’intérieur des blocs alloués, c’est-à-dire la mémoire réservée mais non utilisée par le programme.
Le but est de calculer et d'afficher le résultat de la fragmentation interne. Elle se calcule en récupérant **n** la taille de l'allocation demandée, **size** la taille du bloc, **entete** la taille de l'entete du bloc, le **padding** (il faut toujours arrondir à un multiple de 8 --> alignement), le **reste** (les données non utilisées) et enfin la **fragmentation** (perte totale) qui est la soustraction finale.
<br>

Dans notre implémentation, nous avons choisi d’afficher clairement les différents éléments qui composent cette perte :
**n** : la taille demandée par l’utilisateur,
**header** : la taille de l’entête (8 octets),
**padding** : la différence entre n et sa version alignée au multiple de 8,
**reste** : la mémoire libre restante à l’intérieur du bloc,
et enfin **fragmentation** : la perte totale.


<br>n = 42, size = 80
<br>arrondi_8(42) = 48
<br>entête = 8
<br>padding = 48 − 42 = 6
<br>reste = (80 − 8) − 48 = 72 − 48 = 24
<br>fragmentation = 8 + 6 + 24 = 38

Consulter le [mem.c](src/EX2/mem.c) et le [main](src/EX2/main.c)

Sortie :
```
heap_base = 0x7cca60e26000
  block at 0x7cca60e26000: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e26050: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e260a0: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e260f0: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e26140: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e26190: header=0x00000190 size= 400 flags=0 (free)

heap_end = 0x7cca60e26320
Fragmentation interne totale (somme des tailles - n) = 0 octets soit (0.00%)
allocated 42 bytes at 0x7cca60e26008
heap_base = 0x7cca60e26000
  block at 0x7cca60e26000: header=0x00000051 size=  80 flags=1 (taken)
 | n=42, header=8, padding=6, reste=24 → fragmentation=38 octets (47.50%)
  block at 0x7cca60e26050: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e260a0: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e260f0: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e26140: header=0x00000050 size=  80 flags=0 (free)

  block at 0x7cca60e26190: header=0x00000190 size= 400 flags=0 (free)

heap_end = 0x7cca60e26320
Fragmentation interne totale (somme des tailles - n) = 38 octets soit (47.50%)
```

La sortie indique une fragmentation interne de 38 octets (soit 47.50%).
Cela signifie que 38 octets de mémoire ont été réservés mais ne sont pas réellement utilisés par le programme.

Dans notre calcul, nous avons inclus l’en-tête du bloc dans la fragmentation, ce qui correspond à une vision globale de la perte d’espace (toute la mémoire occupée par le bloc, hors données utiles).

Cependant, si l’on souhaite appliquer la définition stricte de la fragmentation interne, c’est-à-dire en excluant l’en-tête et en ne considérant que la mémoire perdue à l’intérieur du bloc utilisateur, la fragmentation interne descend alors à 30 octets. Ici pour voir la deuxième [version](src/EX2/version2) 

<br>

Résultat: 
```
heap_base = 0x7b3f41804000
  bloc à 0x7b3f41804000: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f41804050: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f418040a0: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f418040f0: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f41804140: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f41804190: header=0x00000190 size= 400 flags=0 (free)

heap_end = 0x7b3f41804320
Fragmentation interne (que le payload) = 0 octets
allocated 42 bytes at 0x7b3f41804008
heap_base = 0x7b3f41804000
  bloc à 0x7b3f41804000: header=0x00000051 size=  80 flags=1 (taken)
    fragmentation (payload) = 30  (pad=6, tail=24)

  bloc à 0x7b3f41804050: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f418040a0: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f418040f0: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f41804140: header=0x00000050 size=  80 flags=0 (free)

  bloc à 0x7b3f41804190: header=0x00000190 size= 400 flags=0 (free)

heap_end = 0x7b3f41804320
Fragmentation interne (que le payload) = 30 octets
Fragmentation interne = 41.67% du payload total alloué
```


## [EX3](src/EX3) : Recyclage des blocs désalloués :

Il faut maintenant que l'on modifie la fonction [mem_release()](src/EX3/mem.c) qui va nous servir à désallouer un bloc pour pouvoir le réutiliser.
Avant cet exercice, un bloc désalloué n’était jamais récupéré : il restait marqué comme “pris” dans le tas, donc inutilisable par la suite.

Tout d'abord, on doit retrouver l'adresse du header : 
```
void *block_ptr = (uint8_t*)ptr - 8;
```
Lorsque mem_alloc() retourne un pointeur, il pointe juste après le header. On doit donc revenir 8 octets en arrière pour retrouver le début du bloc, c’est-à-dire l’emplacement de son en-tête.

Ensuite on a du vérifier que le bloc appartient bien au tas: 
```
assert(block_ptr >= heap_base && block_ptr < heap_end);
```
Le pointeur doit être compris entre heap_base (début du tas) et heap_end (fin du tas).
Cela permet de vérifier que le bloc que l’on veut libérer fait bien partie de la mémoire gérée par notre allocateur.

Ensuite on a lu et décoder le header: 
```
int64_t header = *(int64_t*)block_ptr;
int64_t size   = header & ~0b111;
char    flags  = header & 0b111;
```

On a vérifier que le bloc est pris avec : 
```
assert(flags & 0b001);
```
Comme ça on s’assure que le bloc est bien actuellement alloué avant de le libérer. Ainsi, on évite de “libérer deux fois” le même bloc.

Et enfin on marque le bloc comme libre: 
```
*(int64_t*)block_ptr = size;
```
Ici, on réécrit le header en supprimant les flags. Le bloc est donc désormais considéré comme libre (flag=0).

Résultat constaté:
```
heap_base = 0x7e8db8ba4000
  bloc a 0x7e8db8ba4000: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4050: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40a0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40f0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4140: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7e8db8ba4320
alloc 200: 0x7e8db8ba4198
heap_base = 0x7e8db8ba4000
  bloc a 0x7e8db8ba4000: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4050: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40a0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40f0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4140: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4190: header=0x00000191 size= 400 flags=1 (taken)
heap_end = 0x7e8db8ba4320
alloc 300 (sans free): (nil) (attendu: NULL)
heap_base = 0x7e8db8ba4000
  bloc a 0x7e8db8ba4000: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4050: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40a0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40f0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4140: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4190: header=0x00000191 size= 400 flags=1 (taken)
heap_end = 0x7e8db8ba4320
free 200
heap_base = 0x7e8db8ba4000
  bloc a 0x7e8db8ba4000: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4050: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40a0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40f0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4140: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7e8db8ba4320
alloc 300 (apres free 200): 0x7e8db8ba4198
heap_base = 0x7e8db8ba4000
  bloc a 0x7e8db8ba4000: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4050: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40a0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba40f0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4140: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7e8db8ba4190: header=0x00000191 size= 400 flags=1 (taken)
heap_end = 0x7e8db8ba4320
```

On alloue d'abord 200 octets de mémoire : ils ne peuvent être mis que dans le bloc de 400 octets. Après ça, on veut allouer 300 octets, or le seul bloc étant capable d'accueillir autant de mémoire est déjà taken. Après ça on free (on libère l'espace dans le bloc de 400), alors tout se retrouve à nouveau free. Enfin, maintenant que le dernier bloc est libre, il est possible d'allouer 300 octets en mémoire.

## [EX4](src/EX4) : Découpage des blocs trop grands :
Dans le premier exercice du tp, il n'était pas possible d'allouer les 7 blocs de 42. Pour y remédier maintenant, on va se servir du [découpage](src/EX4/test1) (split) pour se servir d'une partie de l'espace que l'on perd habituellement.

Une fois qu’un bloc libre suffisamment grand est trouvé, on calcule la taille nécessaire (need) et la taille restante (rem) après découpage :
```
int64_t need = length;      // taille totale nécessaire (avec entête)
int64_t rem  = size - need; // reste après découpage
```
Pour le cas ou le bloc est assez grand pour etre découpé: 
Si la taille restante est suffisante pour former un nouveau bloc valide, on réalise le découpage (split).
```
if (rem >= MIN_BLK) {
    int64_t taken_header = need | 0b001; // bloc pris
    *((int64_t*)block_ptr) = taken_header;

    void* new_block = (uint8_t*)block_ptr + need; 
    *((int64_t*)new_block) = rem; // nouveau bloc libre

    return (uint8_t*)block_ptr + 8; // adresse utilisateur
}
```
Dans ce cas, le premier bloc (de taille need) devient occupé (flags = 1), tandis que le second bloc (de taille rem) devient libre (flags = 0).
L’utilisateur reçoit l’adresse juste après les 8 octets d’en-tête, ce qui permet d’utiliser exactement la mémoire demandée tout en gardant le reste disponible pour d’autres allocations.

Et pour le cas ou le bloc est trop petit pour être découpé: 
Si le reste est trop petit pour contenir un bloc complet, il est préférable de ne pas découper. Dans ce cas, on alloue le bloc entier à l’utilisateur :
```
else {
    flags = 0b001;               // bloc occupé
    header = size | flags;
    *((int64_t*)block_ptr) = header;

    return block_ptr + 8;        // adresse utilisateur
}
```
On marque tout le bloc comme pris (flags = 1). Même si une petite partie du bloc n’est pas utilisée, cela évite de créer un bloc trop petit et inutilisable, ce qui permet de limiter la fragmentation dans le tas.
### [Test 1](src/EX4/test1) : Effectuer les 7 allocations de taille 42


```
heap_base = 0x7b1066fc2000
  bloc a 0x7b1066fc2000: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7b1066fc2050: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7b1066fc20a0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7b1066fc20f0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7b1066fc2140: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x7b1066fc2190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x7b1066fc2320
allocated 42 bytes at 0x7b1066fc2008
allocated 42 bytes at 0x7b1066fc2058
allocated 42 bytes at 0x7b1066fc20a8
allocated 42 bytes at 0x7b1066fc20f8
allocated 42 bytes at 0x7b1066fc2148
allocated 42 bytes at 0x7b1066fc2198
allocated 42 bytes at 0x7b1066fc21d0
heap_base = 0x7b1066fc2000
  bloc a 0x7b1066fc2000: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x7b1066fc2038: header=0x00000019 size=  24 flags=1 (taken)
  bloc a 0x7b1066fc2050: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x7b1066fc2088: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x7b1066fc20a0: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x7b1066fc20d8: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x7b1066fc20f0: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x7b1066fc2128: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x7b1066fc2140: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x7b1066fc2178: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x7b1066fc2190: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x7b1066fc21c8: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x7b1066fc2200: header=0x00000120 size= 288 flags=0 (free)
heap_end = 0x7b1066fc2320
tiny = 0x7b1066fc2040 (doit réussir grâce à un bloc de 24 libre)
```

On arrondit la taille d'allocation choisie par l'utilisateur à un multiple de 8 et on ajoute l'entete de 8 octets. Donc pour 42, on demande en réalité 56 octets. On calcule rem (le reste après la découpe) sur le bloc libre trouvé et si rem >= MIN_BLK (8 octets ici), on découpe le bloc : la première partie est marquée “prise” et la seconde “libre”.
<br>
Si le reste est trop petit, (rem < 8), on ne découpe pas et on prend tout le bloc, pour éviter de créer un fragment inutilisable.
<br>
<br>
Les 7 allocations réussissent car chaque mem_alloc(42), consomme 56 octets, sur un bloc de 80, il reste 24. On découpe en 56(pris) + 24(libre). A la fin, ça fait 5 allocations et 5 fragments libres de 24.
<br>
Il manque 2 allocations à faire : on les fait dans le bloc de 400 qui deviendra 56 (pris) + 56(pris) + 288(libre).
<br>
Finalement, les 7 allocations de 56 (avec l'entete) tiennent dans la structure donnée dans la consigne.


### [Test 2](src/EX4/test2) : Combien d'allocations successives de 42 octets peut-on faire en partant de l'état initial du tas ?

L'état initial du tas est de 5 blocs libres de 80 et de un bloc libre de 400 octets. Chaque allocation de 42 consomme 56. Sur un bloc de 80, après découpe, il reste 24 libres alors on obtient 5 allocations à partir des 5 blocs de 80 et 5 fragments libres de 24.
<br>
Sur le bloc de 400, les découpes successives donnent 400, 344, 288, 232, 176, 120, 64. Les 6 premières allocations se font en découpant les blocs puis il reste un bloc de 64 dans lequel on met la 7eme allocation. Donc on a 7 allocations dans la zone de 400.
<br>
On a donc 5+7 = 12 allocations de 42 qui réussissent et la 13e échoue car il ne reste que des fragments de 24, qui sont trop petits pour accueillir 56. 12 allocations successives de 42 passent mais la 13eme échoue.

```
heap_base = 0x78b5451b8000
  bloc a 0x78b5451b8000: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x78b5451b8050: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x78b5451b80a0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x78b5451b80f0: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x78b5451b8140: header=0x00000050 size=  80 flags=0 (free)
  bloc a 0x78b5451b8190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x78b5451b8320
alloc[ 1] -> 0x78b5451b8008
alloc[ 2] -> 0x78b5451b8058
alloc[ 3] -> 0x78b5451b80a8
alloc[ 4] -> 0x78b5451b80f8
alloc[ 5] -> 0x78b5451b8148
alloc[ 6] -> 0x78b5451b8198
alloc[ 7] -> 0x78b5451b81d0
alloc[ 8] -> 0x78b5451b8208
alloc[ 9] -> 0x78b5451b8240
alloc[10] -> 0x78b5451b8278
alloc[11] -> 0x78b5451b82b0
alloc[12] -> 0x78b5451b82e8
alloc[13] -> (nil)

==> Première allocation qui échoue: essai #13

Total d'allocations de 42 qui ont REUSSI: 12
heap_base = 0x78b5451b8000
  bloc a 0x78b5451b8000: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b8038: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x78b5451b8050: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b8088: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x78b5451b80a0: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b80d8: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x78b5451b80f0: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b8128: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x78b5451b8140: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b8178: header=0x00000018 size=  24 flags=0 (free)
  bloc a 0x78b5451b8190: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b81c8: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b8200: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b8238: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b8270: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b82a8: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b82e0: header=0x00000039 size=  56 flags=1 (taken)
  bloc a 0x78b5451b8318: header=0x00000008 size=   8 flags=0 (free)
heap_end = 0x78b5451b8320

```

### [Test 3](src/EX4/test3) : La réallocation échoue :

On voit que de cette manière, en découpant les blocs, il n'est plus possible de réallouer les blocs. En effet, comme il n’y a pas de fusion, les deux blocs libres adjacents (contigus) de 208 et 192 octets ne sont pas réunis en 400, donc mem_alloc(300) renvoie NULL et le test “allouer 300 après libération de 200” échoue si on s’attendait à une réussite.

```
heap_base = 0x73efba805000
  bloc à 0x73efba805000: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805050: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba8050a0: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba8050f0: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805140: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805190: header=0x00000190 size= 400 flags=0 (free)
heap_end = 0x73efba805320

alloc 200 -> 0x73efba805198
heap_base = 0x73efba805000
  bloc à 0x73efba805000: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805050: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba8050a0: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba8050f0: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805140: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805190: header=0x000000d1 size= 208 flags=1 (taken)
  bloc à 0x73efba805260: header=0x000000c0 size= 192 flags=0 (free)
heap_end = 0x73efba805320

release 200
heap_base = 0x73efba805000
  bloc à 0x73efba805000: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805050: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba8050a0: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba8050f0: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805140: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805190: header=0x000000d0 size= 208 flags=0 (free)
  bloc à 0x73efba805260: header=0x000000c0 size= 192 flags=0 (free)
heap_end = 0x73efba805320

alloc 300 -> (nil)  (attendu: NULL sans fusion)
heap_base = 0x73efba805000
  bloc à 0x73efba805000: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805050: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba8050a0: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba8050f0: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805140: header=0x00000050 size=  80 flags=0 (free)
  bloc à 0x73efba805190: header=0x000000d0 size= 208 flags=0 (free)
  bloc à 0x73efba805260: header=0x000000c0 size= 192 flags=0 (free)
heap_end = 0x73efba805320
```
Le dernier paragraphe n'indique que des free, il n'est plus possible d'allouer 300 dans un bloc dans lequel il a déjà été alloué de la mémoire.






## [EX5](src/EX5) : Boundary tags

Jusqu’à présent, l’allocateur ne pouvait pas encore fusionner les blocs libres entre eux. Dès l'introduction des boundary tags, on va pouvoir fusionner tous les blocs (de 80 et 400) en un seul gros bloc libre de 800 avec header et footer.



### Initialisation du tas (mem_init)

Chaque bloc libre possède :

- Un **header** (début du bloc) : contient la taille totale du bloc et les flags (pris/libre).  
- Un **footer** (fin du bloc) : copie exacte du header.  
La **taille minimale d’un bloc libre** est fixée à 16 octets pour pouvoir stocker à la fois le header et le footer.


```
#define MIN_BLK 16                  // Taille minimale d'un bloc libre (header + footer)

void * heap_base = NULL;            // Adresse du début du tas
void * heap_end  = NULL;            // Adresse juste après la fin du tas
int mem_initialized = 0;            // Indique si le tas est initialisé
```
Ici MIN_BLK = 16 : nécessaire pour contenir header + footer même si le payload est vide et heap_base et heap_end servent à parcourir le tas


### Initialisation du tas (mem_init)
```
heap_base = mmap(NULL, 800, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
assert(heap_base != MAP_FAILED);             // Vérification de la réussite de l'allocation

heap_end = (char*)heap_base + 800;          // Adresse juste après la fin du tas
```
Ici, mmap réserve 800 octets de mémoire pour le tas, et heap_end est utilisé pour contrôler la fin du parcours du tas dans les fonctions mem_alloc et mem_show_heap.

Création du bloc libre initial: 
```
int64_t size = 800;                          // Taille totale du tas

int64_t header = size | 0b000;               // Header = taille + flag "libre" (000)
*((int64_t*)heap_base) = header;             // Écriture du header au début du bloc

void *footer_ptr = (char*)heap_base + size - 8;
*((int64_t*)footer_ptr) = header;            // Écriture du footer à la fin du bloc
```
Ici, On crée un seul bloc libre couvrant tout le tas. Le header stocke la taille et le flag libre et le footer permet d’accéder directement au bloc précédent lors d’une libération.

Par exemple: tas = 800 octets, header et footer = 0x320.

### Allocation d'un bloc (mem_alloc):
Lors de l’allocation, on parcourt le tas pour trouver un bloc libre suffisamment grand :
```
size   = header & ~0b111;  // taille totale du bloc
flags  = header & 0b111;   // 3 bits de statut

```
size : on masque les 3 bits de flags pour obtenir la taille réelle du bloc.
flags : indique si le bloc est libre (0) ou pris (1).

Si un bloc libre est trouvé et qu’il est plus grand que nécessaire:
```
int64_t need = length;        // taille demandée + header/footer
int64_t rem  = size - need;   // reste du bloc après allocation

if (rem >= MIN_BLK) {
    int64_t taken_header = need | 0b001;           
    *((int64_t*)block_ptr) = taken_header;         
    void* taken_footer = (char*)block_ptr + need - 8;
    *((int64_t*)taken_footer) = taken_header;

    void* new_block = (char*)block_ptr + need;      
    int64_t new_header = rem | 0b000;              
    *((int64_t*)new_block) = new_header;          
    void* new_footer = (char*)new_block + rem - 8; 
    *((int64_t*)new_footer) = new_header;         

    return (char*)block_ptr + 8;  // adresse utilisateur après header
}
```
Ici le bloc est découpé en deux :
Bloc alloué avec flags = 1 (header + footer).
Bloc restant libre avec flags = 0 (header + footer).
La taille minimale du bloc libre restant est vérifiée avec MIN_BLK.

Par exemple: allocation de 100 octets → besoin total = 120 octets (100 + 16) ; reste = 680 octets → nouveau bloc libre créé.


Si le bloc est juste assez grand: 
```
int64_t new_header = size | 0b001;             
*((int64_t*)block_ptr) = new_header;           
void* footer_ptr = (char*)block_ptr + size - 8;
*((int64_t*)footer_ptr) = new_header;
return (char*)block_ptr + 8;
```
Le bloc est alloué entièrement, pas de découpe nécessaire, le header et footer sont mis à jour.

### Libération d’un bloc (mem_release)
Lors de la libération, on marque le bloc comme libre et on met à jour le header et le footer :

```
void *block_ptr = (uint8_t*)ptr - 8;          // début du bloc
int64_t header = *(int64_t*)block_ptr;
int64_t size = header & ~0b111;

int64_t new_header = size | 0b000;            // flags = 0 (libre)
*((int64_t*)block_ptr) = new_header;
void *footer_ptr = (char*)block_ptr + size - 8;
*((int64_t*)footer_ptr) = new_header;
```
ptr pointe sur le payload utilisateur → on recule de 8 octets pour atteindre le header.
new_header = taille + flag libre.
Le footer est mis à jour pour permettre la fusion avec le bloc précédent dans l exercice suivant.

### Affichage du tas (mem_show_heap)
```
int64_t header = *(int64_t*)block_ptr;
char flags = header & 0b111;
int64_t size = header & ~0b111;

if((size < 16) || (size % 8 != 0)) {
    printf("error: block at %p has incorrect size %ld\n", block_ptr, size);
    exit(1);
}

void* footer_ptr = (char*)block_ptr + size - 8;
int64_t footer = *((int64_t*)footer_ptr);

printf("  block at %p: header=0x%08lx footer=0x%08lx size=%4ld flags=%d (%s)\n",
       block_ptr, header, footer, size, flags,
       (flags ? "taken" : "free"));

block_ptr = (char*)block_ptr + size;
```

Ici, on vérifie que size >= MIN_BLK et multiple de 8.

Lecture du footer pour confirmer l’intégrité des boundary tags.

Affichage clair du bloc pour visualiser allocations et libérations.

Sortie :
```
heap_base = 0x7de64b409000
  bloc a 0x7de64b409000: header=0x00000320 footer=0x00000320 size= 800 flags=0 (free)
heap_end = 0x7de64b409320

alloc(100) -> 0x7de64b409008
heap_base = 0x7de64b409000
  bloc a 0x7de64b409000: header=0x00000079 footer=0x00000079 size= 120 flags=1 (taken)
  bloc a 0x7de64b409078: header=0x000002a8 footer=0x000002a8 size= 680 flags=0 (free)
heap_end = 0x7de64b409320

alloc(200) -> 0x7de64b409080
heap_base = 0x7de64b409000
  bloc a 0x7de64b409000: header=0x00000079 footer=0x00000079 size= 120 flags=1 (taken)
  bloc a 0x7de64b409078: header=0x000000d9 footer=0x000000d9 size= 216 flags=1 (taken)
  bloc a 0x7de64b409150: header=0x000001d0 footer=0x000001d0 size= 464 flags=0 (free)
heap_end = 0x7de64b409320

free(100)
heap_base = 0x7de64b409000
  bloc a 0x7de64b409000: header=0x00000078 footer=0x00000078 size= 120 flags=0 (free)
  bloc a 0x7de64b409078: header=0x000000d9 footer=0x000000d9 size= 216 flags=1 (taken)
  bloc a 0x7de64b409150: header=0x000001d0 footer=0x000001d0 size= 464 flags=0 (free)
heap_end = 0x7de64b409320

free(200)
heap_base = 0x7de64b409000
  bloc a 0x7de64b409000: header=0x00000078 footer=0x00000078 size= 120 flags=0 (free)
  bloc a 0x7de64b409078: header=0x000000d8 footer=0x000000d8 size= 216 flags=0 (free)
  bloc a 0x7de64b409150: header=0x000001d0 footer=0x000001d0 size= 464 flags=0 (free)

```
Il démontre bien les trois points demandés :
mem_init() : au lancement, mem_show_heap() affiche un seul bloc libre de 800 (on le voit dans le premier paragraphe).<br>
mem_show_heap() : affiche aussi le footer (à chaque état).<br>
mem_alloc / mem_release : à chaque modif, header et footer sont mis à jour (visible après chaque alloc/free).<br>

## [EX6](src/EX6) : Défragmentation du tas par fusion des blocs désalloués

Le but de l'exercice est de donner exactement la bonne quantité de mémoire nécessaire et de façon organisée pour ne pas avoir plusieurs petits morceaux de mémoire inutiles.
Dans mem_release(), on fusionne les blocs libres adjacents pour former de plus grands blocs, on se retrouve donc avec 4 cas à couvrir :<br>

**Cas 1** : Aucun voisin libre : On marque B libre dans le header de B (dans le footer aussi). On ne peut rien faire car en lisant le footer du voisin à gauche, le flag est taken et en lisant le header du voisin à droite, le flag est aussi taken. Pas de fusion possible.<br>

**Cas 2** : P occupé et S libre : on marque B libre et on calcule la nouvelle taille du nouveau bloc B+S : new_size = size(B) + size(S), le header du bloc fusionné reste à l'adresse de B (parce que B était à gauche) mais le footer du bloc fusionné est à la fin de S (car S était à droite). Le bloc B est bien agrandi en ayant fusionné avec S : fusion à droite. taille = size(B)+size(S). Après fusion, il ne reste plus que deux blocs, un de 120 et l'autre de 680, le tout fait bien 800.

**Cas 3** : P libre et S occupé : On libère P puis B et on obtient un bloc libre de 240 à l'adresse de P. Le header du bloc fusionné est à l'adresse de P et son footer est à la fin de B. Le bloc P est donc agrandi. taille = size(P)+size(B). 

**Cas 4** : P et S sont libres : On répète les étapes précédantes en commençant à fusionner à droite puis fusionner le gros bloc avec P à gauche.
(P+(B+S)). On vérifie dans la sortie qu'il ne reste qu'un seul bloc libre de 800.


Il est aussi important d'avoir obligatoirement MIN_BLK = 16 ! 8 octets de header et 8 octets de footer, il ne faut pas créer un reste plus petit que 16 octets sinon il sera perdu.

Pour libérer : 

On regarde les voisins du bloc B :
```
void *next_block = (char*)block_ptr + size;
void *prev_footer_ptr = (char*)block_ptr - 8;
```

Si les voisins sont occupés :
```
// bloc marqué libre
int64_t new_header = size | 0b000;
*((int64_t*)block_ptr) = new_header;  
void *footer_ptr = (char*)block_ptr + size - 8;
*((int64_t*)footer_ptr) = new_header;
```
On ne fait aucune fusion, le bloc est libéré, sans toucher aux voisins.

Si le bloc suivant est libre et que le précédent est occupé :
```
if (next_flags == 0) { // bloc suivant libre
    size += next_size;               // nouvelle taille = B + S
    new_header = size | 0b000;       // bloc fusionné libre
    *((int64_t*)block_ptr) = new_header;
    footer_ptr = (char*)block_ptr + size - 8;
    *((int64_t*)footer_ptr) = new_header;
}
```
On fusionne avec le suivant.


Si le bloc précédent est libre et que le suivant est occupé :
```
if (prev_flags == 0) { // bloc précédent libre
    void *prev_block = (char*)block_ptr - prev_size;
    size += prev_size;                // nouvelle taille = P + B
    new_header = size | 0b000;       // bloc fusionné libre
    *((int64_t*)prev_block) = new_header;
    footer_ptr = (char*)prev_block + size - 8;
    *((int64_t*)footer_ptr) = new_header;
    block_ptr = prev_block;           // pointer sur le bloc fusionné
}
```
On fusionne avec le bloc précédent et il devient le nouveau bloc fusionné.

Si tous les voisins sont libres, on fusionne les trois blocs :
```
// fusion avec suivant si libre
if (next_flags == 0) { ... }

// fusion avec précédent si libre
if (prev_flags == 0) { ... }
```
- Si les deux blocs voisins sont occupés, alors il suffit de marquer le bloc B comme libre, sans fusion.
- Si le bloc suivant S est libre mais pas le précédent P, alors il faut fusionner B avec S pour obtenir un bloc libre plus grand à droite.
- Si le bloc précédent P est libre, mais pas le bloc suivant S, alors il faut fusionner P avec B pour obtenir un bloc libre plus grand à gauche.
- Si les deux blocs voisins sont libres, alors il faut fusionner P, B et S pour obtenir un unique bloc libre englobant les trois blocs.

Sortie :
```
heap_base = 0x75658cf4c000
  bloc à 0x75658cf4c000: header=0x00000320 footer=0x00000320 size= 800 flags=0 (free)
heap_end = 0x75658cf4c320
Scénario 1 : free(B) avec deux voisins PRIS (pas de fusion)
heap_base = 0x75658cf4c000
  bloc à 0x75658cf4c000: header=0x00000079 footer=0x00000079 size= 120 flags=1 (taken)
  bloc à 0x75658cf4c078: header=0x00000078 footer=0x00000078 size= 120 flags=0 (free)
  bloc à 0x75658cf4c0f0: header=0x000000d9 footer=0x000000d9 size= 216 flags=1 (taken)
  bloc à 0x75658cf4c1c8: header=0x00000158 footer=0x00000158 size= 344 flags=0 (free)
heap_end = 0x75658cf4c320

Scénario 2 : S LIBRE, P PRIS -> fusion B+S (droite)
heap_base = 0x75658cf4c000
  bloc à 0x75658cf4c000: header=0x00000079 footer=0x00000079 size= 120 flags=1 (taken)
  bloc à 0x75658cf4c078: header=0x000002a8 footer=0x000002a8 size= 680 flags=0 (free)
heap_end = 0x75658cf4c320

Scénario 3 : P LIBRE, S PRIS -> fusion P+B (gauche)
heap_base = 0x75658cf4c000
  bloc à 0x75658cf4c000: header=0x000000f0 footer=0x000000f0 size= 240 flags=0 (free)
  bloc à 0x75658cf4c0f0: header=0x000000d9 footer=0x000000d9 size= 216 flags=1 (taken)
  bloc à 0x75658cf4c1c8: header=0x00000158 footer=0x00000158 size= 344 flags=0 (free)
heap_end = 0x75658cf4c320

Scénario 4 : P et S LIBRES -> fusion P+B+S (gros bloc)
heap_base = 0x75658cf4c000
  bloc à 0x75658cf4c000: header=0x00000320 footer=0x00000320 size= 800 flags=0 (free)
heap_end = 0x75658cf4c320
```