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

