
# ProjetC_Crash_Tech_Krm_Ysmn_Alyssa

Ce projet consiste à faire un programme permettant d'analyser des données concernant les accidents de la route en France entre 2005 et 2024. Le programme utilise un fichier CSV contenant des informations sur les différents accidents, notamment l'année de l'accident, les véhicules impliqués ainsi que les caractéristiques des victimes. 
Le programme propose plusieurs modes permettant d'étudier les différentes données.


**Compilation du Programme  :
La compilation est réalisée à l'aide d'un Makefile.
Pour lancer le programme, il faut ouvrir un terminal puis s'introduire dans le dossier du projet où se situe le "makefile" avec la commande "cd ...". Ensuite pour compiler les différents fichiers du programme il suffit d'écrire "make" dans le terminal qui crée l'exécutable nommé exec.
S'il y a déjà un exécutable "exec" lors de la récupération du projet et que l'execution de ce dernier ne marche pas, il est possible d'en recréer un nouveau. 
Pour ce faire, il suffira d'écrire dans le terminal "make clean" pour le supprimer, puis de réecrire "make" pour créer un nouvel executable.


**Execution du programme :
Le programme a besoin de 2 arguments pour être lancé. D'abord le mode qu'on souhaite utilisé soit YEAR_DATA soit AGE_DATA soit CRASH_DATA et ensuite le fichier CSV possédant les différentes données. Il faut donc utiliser la commande : ./exec MODE fichier.csv . En cas d'erreur lors du lancement du programme, un message d'erreur sera affiché à l'utilisateur. 
Après avoir lancé le programme avec le mode souhaité, il suffira de suivre les indications affichées dans le terminal.


**Differents mode : 
  Mode YEAR_DATA : Ce mode permet de consulter des statistiques sur les accidents de la route pour chaque année de 2005 à 2024. Pour chaque année, le programme compte le nombre d'accidents ainsi que le nombre de victimes indemnes, le nombre de victimes tuées, le nombre de victimes gravement blessées et le nombre de victimes légèrement blessées.
D'abord l'utilisateur peut saisir l'année qu'il souhaite consulter. Si l'année saisie n'est pas comprise entre 2005 et 2024, le programme redemande à l'utilisateur de saisir une année valide. Puis l'utilisateur pourra si il veut afficher les meilleures et les pires années selon le nombre d'accidents, le nombre de blessés graves, de blessés légers et de personnes décédées.

  Mode AGE_DATA : Ce mode permet d'analyser les victimes en fonction de leur âge. Les données sont stockées dans une liste chaînée. Chaque maillon correspond à un âge et contient des statistiques sur les victimes, réparties selon leur genre et leur type. Le programme prend en compte trois catégories de genre : les hommes, les femmes et les personnes dont le genre n'est pas renseigné et 3 types d'usagers : les conducteurs, les passagers et les piétons. L'utilisateur pourra alors choisir les statistiques qu'il souhaite voir. Il peut notamment choisir d'afficher les résultats selon le genre ou le type d'usager. L'utilisateur peut choisir d'afficher les statistiques pour un genre particulier ou un type d'usager particulier. Il peut également combiner les deux filtres, par exemple pour obtenir les statistiques concernant uniquement les hommes piétons. Les résultats sont également affichés sous forme de tranches d'âge de 5 ans.
  
  Mode CRASH_DATA : Ce mode permet de rechercher un accident à partir de son année et de son identifiant. Le programme demande a l'utilisateur de mettre l'année de l'accident puis son identifiant. Si l'accident n'est pas trouvé, le programme demandera à l'utilisateur de recommencer. Sinon il affichera les différents véhicules impliqués dans l'accident, le type de trajet de chaque véhicule et les victimes associé à chaque véhicule avec leur âge, leur genre, et la gravité des blessures.
  
  Enfin on a ajouté deux modes supplémentaires que l'utilisateur peut également choisir : le mode AGE_SUPPLEMENTAIRE qui reprend le traitement du mode AGE_DATA en construisant une liste chaînée contenant les statistiques des victimes pour chaque âge et le mode PLACE_DATA qui permet d'obtenir les pourcentages de passagers indemnes, décédés, gravement blessés et légèrement blessés par rapport au nombre total de passagers. 

Il y a également Les modes PUPROSE_DATA qui va afficher les gravités des accidents en fonction des trajets 
Et COMPARE_DATA qui va comparer deux années entre elles en termes d'accidents et de gravité



