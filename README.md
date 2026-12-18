# TP_Prog_Syst-me

## Question 1

J'affiche le message d'accueil et le prompt avec write. On donne la longueur du texte à write avec strlen.

## Question 2

Je lis la commande avec read. On enleve le \\n à la fin, sinon la commande n'est pas trouvée.

Ensuite je fais un fork. L'enfant lance la commande avec execlp et le parent attend avec wait. Si on fait execlp sans fork, le shell est remplacé par la commande et s'arrête. J'ai mis un exit après execlp pour le cas où la commande n'existe pas.

Tout ça est dans un while(1) pour revenir au prompt après chaque commande.

## Question 3

Pour Ctrl+D, read renvoie 0, donc je teste ça et je sors de la boucle. Pour exit, je compare la commande avec strncmp.

## Question 4

Je remplace wait(NULL) par wait(\&status). Status contient la façon dont la commande s'est terminée, mais tout est rangé dans un seul entier, donc on ne peut pas l'afficher directement. J'utilise les macros de sys/wait.h pour récupérer les infos.

Une commande peut finir normalement ou être tuée par un signal. WIFEXITED dit si elle a fini normalement, et dans ce cas WEXITSTATUS donne son code de retour. WIFSIGNALED dit si elle a été tuée par un signal, et WTERMSIG donne le numéro du signal.

Comme write n'affiche pas de nombres, j'utilise snprintf pour écrire le prompt dans un tableau, puis je l'affiche avec write.

## Question 5

J'appelle clock\_gettime avant le fork et après le wait, puis je fais la différence en millisecondes. Au début je mesurais avant le wait et j'avais toujours 0 ms.

Pour tester, j'ai lancé date et j'ai eu 6 ms.

## Question 6

Avant, si on tapait "ls -l", le shell cherchait un programme qui s'appelle "ls -l" et ne le trouvait pas. Je coupe donc la ligne au premier espace : le premier mot va dans command et le reste dans argument.

Ensuite il y a deux cas. S'il n'y a pas d'argument, je fais execlp(command, command, NULL), sinon execlp(command, command, argument, NULL).

## Question 7

Pour les redirections, j'arrête de copier l'argument quand je tombe sur un < ou un >. Je garde le symbole dans typeredirection, je saute les espaces, et le reste de la ligne est le nom du fichier.

La redirection se fait dans l'enfant, juste avant execlp. J'ouvre le fichier avec open, puis dup2 branche la sortie (pour >) ou l'entrée (pour <) sur ce fichier. La commande écrit ou lit comme d'habitude sans savoir que c'est un fichier. Si on le faisait dans le parent, le prompt partirait aussi dans le fichier.

Pour > j'ouvre avec O_WRONLY, O_CREAT et O_TRUNC, pour créer le fichier ou le vider s'il existe déjà. Pour < j'ouvre juste en lecture.

J'ai testé avec ls > filelist.txt puis wc -l < filelist.txt.

## Question 8

Pour le pipe, je traite | comme une redirection : ce qui est après le | (par exemple "wc -l") est coupé une deuxième fois en commande et argument.

Je crée le pipe avec pipe() avant les fork, pour que les deux enfants l'aient. Le premier enfant branche sa sortie sur le pipe avec dup2 et lance la commande de gauche. Le deuxième branche son entrée sur le pipe et lance celle de droite.

Il faut bien fermer les bouts du pipe. wc lit jusqu'à ce que plus personne n'ait le bout écriture ouvert, donc si le parent ou le deuxième enfant le garde, wc attend pour toujours et le shell bloque.

Le parent attend les deux enfants avec waitpid. Le prompt affiche le résultat de la commande de droite, comme bash. J'ai aussi déplacé le calcul du temps et le snprintf après le if/else, pour que le prompt soit mis à jour avec ou sans pipe.

J'ai testé avec ls | wc -l.
