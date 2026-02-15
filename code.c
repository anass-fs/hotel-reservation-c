#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int numero;
    char type[10];
    int libre;
    float prix;
} Chambre;

typedef struct
{
    int id;
    char nom[50];
    char telephone[15];
} Client;

typedef struct
{
    int id;
    int idClient;
    int numeroChambre;
    char dateDebut[11];
    char dateFin[11];
} Reservation;


void ajouterChambre(Chambre **chambres, int *nbChambres)
{
    Chambre nouvelleChambre;
    printf("Entrez le numero de la chambre: ");
    scanf("%d", &nouvelleChambre.numero);

    for (int i = 0; i < *nbChambres; i++)
    {
        if ((*chambres)[i].numero == nouvelleChambre.numero)
        {
            printf("Le numero de la chambre existe deja.\n");
            return;
        }
    }

    printf("Entrez le type de la chambre (Simple, Double, Suite): ");
    scanf("%s", nouvelleChambre.type);
    printf("Entrez le prix de la chambre: ");
    scanf("%f", &nouvelleChambre.prix);
    nouvelleChambre.libre = 1;

    *chambres = realloc(*chambres, (*nbChambres + 1) * sizeof(Chambre));
    (*chambres)[*nbChambres] = nouvelleChambre;
    (*nbChambres)++;
    printf("Chambre ajoutee avec succes!\n");
}

void modifierChambre(Chambre *chambres, int nbChambres)
{
    int numero;
    printf("Entrez le numero de la chambre a modifier: ");
    scanf("%d", &numero);

    for (int i = 0; i < nbChambres; i++)
    {
        if (chambres[i].numero == numero)
        {
            printf("Entrez le nouveau type de la chambre: ");
            scanf("%s", chambres[i].type);
            printf("Entrez le nouveau prix de la chambre: ");
            scanf("%f", &chambres[i].prix);
            printf("Chambre modifiee avec succes!\n");
            return;
        }
    }
    printf("Chambre non trouvee.\n");
}

void consulterChambres(Chambre *chambres, int nbChambres)
{
    for (int i = 0; i < nbChambres; i++)
    {
        printf("Chambre %d: Type: %s, Prix: %.2f, %s\n", chambres[i].numero,
               chambres[i].type, chambres[i].prix, chambres[i].libre ? "Libre" : "Occupee");
    }
}

void supprimerChambre(Chambre **chambres, int *nbChambres)
{
    int numero;
    printf("Entrez le numero de la chambre a supprimer: ");
    scanf("%d", &numero);

    for (int i = 0; i < *nbChambres; i++)
    {
        if ((*chambres)[i].numero == numero)
        {
            if ((*chambres)[i].libre == 0)
            {
                printf("La chambre n'est pas libre et ne peut pas etre supprimee.\n");
                return;
            }
            for (int j = i; j < *nbChambres - 1; j++)
            {
                (*chambres)[j] = (*chambres)[j + 1];
            }
            *chambres = realloc(*chambres, (*nbChambres - 1) * sizeof(Chambre));
            (*nbChambres)--;
            printf("Chambre supprimee avec succes!\n");
            return;
        }
    }
    printf("Chambre non trouvee.\n");
}
void afficherChambresParType(Chambre *chambres, int nbChambres)
{
    printf("Chambres de type Simple:\n");
    for (int i = 0; i < nbChambres; i++)
    {
        if (strcmp(chambres[i].type, "simple") == 0)
        {
            printf("Chambre %d: Prix %.2f, %s\n", chambres[i].numero, chambres[i].prix, chambres[i].libre ? "Libre" : "Occupee");
        }
    }

    printf("\nChambres de type Double:\n");
    for (int i = 0; i < nbChambres; i++)
    {
        if (strcmp(chambres[i].type, "double") == 0)
        {
            printf("Chambre %d: Prix %.2f, %s\n", chambres[i].numero, chambres[i].prix, chambres[i].libre ? "Libre" : "Occupee");
        }
    }

    printf("\nChambres de type Suite:\n");
    for (int i = 0; i < nbChambres; i++)
    {
        if (strcmp(chambres[i].type, "suite") == 0)
        {
            printf("Chambre %d: Prix %.2f, %s\n", chambres[i].numero, chambres[i].prix, chambres[i].libre ? "Libre" : "Occupee");
        }
    }
}

void ajouterClient(Client **clients, int *nbClients)
{
    Client nouveauClient;
    printf("Entrez l'ID du client: ");
    scanf("%d", &nouveauClient.id);

    for (int i = 0; i < *nbClients; i++)
    {
        if ((*clients)[i].id == nouveauClient.id)
        {
            printf("L'ID du client existe deja.\n");
            return;
        }
    }

    printf("Entrez le nom du client: ");
    scanf("%s", nouveauClient.nom);
    printf("Entrez le telephone du client: ");
    scanf("%s", nouveauClient.telephone);

    *clients = realloc(*clients, (*nbClients + 1) * sizeof(Client));
    (*clients)[*nbClients] = nouveauClient;
    (*nbClients)++;
    printf("Client ajoute avec succes!\n");
}

void modifierClient(Client *clients, int nbClients)
{
    int id;
    printf("Entrez l'ID du client a modifier: ");
    scanf("%d", &id);

    for (int i = 0; i < nbClients; i++)
    {
        if (clients[i].id == id)
        {
            printf("Entrez le nouveau nom du client: ");
            scanf("%s", clients[i].nom);
            printf("Entrez le nouveau telephone du client: ");
            scanf("%s", clients[i].telephone);
            printf("Client modifie avec succes!\n");
            return;
        }
    }
    printf("Client non trouve.\n");
}

void supprimerClient(Client **clients, int *nbClients, Reservation *reservations, int nbReservations)
{
    int id;
    printf("Entrez l'ID du client a supprimer: ");
    scanf("%d", &id);


    for (int i = 0; i < nbReservations; i++)
    {
        if (reservations[i].idClient == id)
        {
            printf("Le client a des reservations actives et ne peut pas etre supprime.\n");
            return;
        }
    }

    for (int i = 0; i < *nbClients; i++)
    {
        if ((*clients)[i].id == id)
        {
            for (int j = i; j < *nbClients - 1; j++)
            {
                (*clients)[j] = (*clients)[j + 1];
            }
            *clients = realloc(*clients, (*nbClients - 1) * sizeof(Client));
            (*nbClients)--;
            printf("Client supprime avec succes!\n");
            return;
        }
    }
    printf("Client non trouve.\n");
}

void consulterClients(Client *clients, int nbClients)
{
    for (int i = 0; i < nbClients; i++)
    {
        printf("Client ID: %d, Nom: %s, Telephone: %s\n", clients[i].id,
               clients[i].nom, clients[i].telephone);
    }
}


void creerReservation(Reservation **reservations, int *nbReservations, Chambre *chambres, int nbChambres, Client *clients, int nbClients)
{
    Reservation nouvelleReservation;
    printf("Entrez l'ID de la reservation: ");
    scanf("%d", &nouvelleReservation.id);

    for (int i = 0; i < *nbReservations; i++)
    {
        if ((*reservations)[i].id == nouvelleReservation.id)
        {
            printf("L'ID de la reservation existe deja.\n");
            return;
        }
    }

    printf("Entrez l'ID du client: ");
    scanf("%d", &nouvelleReservation.idClient);
    int clientTrouve = 0;
    for (int i = 0; i < nbClients; i++)
    {
        if (clients[i].id == nouvelleReservation.idClient)
        {
            clientTrouve = 1;
            break;
        }
    }
    if (!clientTrouve)
    {
        printf("Client non trouve.\n");
        return;
    }

    printf("Entrez le numero de la chambre: ");
    scanf("%d", &nouvelleReservation.numeroChambre);

    int chambreTrouvee = 0;
    for (int i = 0; i < nbChambres; i++)
    {
        if (chambres[i].numero == nouvelleReservation.numeroChambre && chambres[i].libre == 1)
        {
            chambreTrouvee = 1;
            break;
        }
    }
    if (!chambreTrouvee)
    {
        printf("La chambre n'est pas disponible.\n");
        return;
    }


    strcpy(nouvelleReservation.dateDebut, "01/01/2025");
    strcpy(nouvelleReservation.dateFin, "07/01/2025");

    *reservations = realloc(*reservations, (*nbReservations + 1) * sizeof(Reservation));
    (*reservations)[*nbReservations] = nouvelleReservation;
    (*nbReservations)++;

    for (int i = 0; i < nbChambres; i++)
    {
        if (chambres[i].numero == nouvelleReservation.numeroChambre)
        {
            chambres[i].libre = 0;
            break;
        }
    }

    printf("Reservation creee avec succes!\n");
}

void consulterReservations(Reservation *reservations, int nbReservations, Chambre *chambres)
{
    for (int i = 0; i < nbReservations; i++)
    {
        printf("Reservation ID: %d, Client ID: %d, Chambre Numero: %d, Dates: %s a %s\n",
               reservations[i].id, reservations[i].idClient, reservations[i].numeroChambre,
               reservations[i].dateDebut, reservations[i].dateFin);
    }
}

void supprimerReservation(Reservation **reservations, int *nbReservations, Chambre *chambres, int nbChambres)
{
    int idReservation;
    printf("Entrez l'ID de la reservation a supprimer: ");
    scanf("%d", &idReservation);

    for (int i = 0; i < *nbReservations; i++)
    {
        if ((*reservations)[i].id == idReservation)
        {

            for (int j = 0; j < nbChambres; j++)
            {
                if (chambres[j].numero == (*reservations)[i].numeroChambre)
                {
                    chambres[j].libre = 1;
                    break;
                }
            }

            for (int j = i; j < *nbReservations - 1; j++)
            {
                (*reservations)[j] = (*reservations)[j + 1];
            }
            *reservations = realloc(*reservations, (*nbReservations - 1) * sizeof(Reservation));
            (*nbReservations)--;
            printf("Reservation supprimee avec succes!\n");
            return;
        }
    }
    printf("Reservation non trouvee.\n");
}

void genererFacture(Reservation *reservations, int nbReservations, Chambre *chambres, Client *clients)
{
    int idReservation;
    printf("Entrez l'ID de la reservation pour generer la facture: ");
    scanf("%d", &idReservation);

    for (int i = 0; i < nbReservations; i++)
    {
        if (reservations[i].id == idReservation)
        {
            int clientID = reservations[i].idClient;
            int chambreNum = reservations[i].numeroChambre;
            for (int j = 0; j < clients; j++)
            {
                if (clients[j].id == clientID)
                {
                    printf("Facture:\nClient: %s, Telephone: %s\n", clients[j].nom, clients[j].telephone);
                    for (int k = 0; k < chambres; k++)
                    {
                        if (chambres[k].numero == chambreNum)
                        {
                            printf("Chambre: %d, Type: %s, Prix: %.2f\n", chambres[k].numero, chambres[k].type, chambres[k].prix);
                            break;
                        }
                    }
                    printf("Total: %.2f\n", chambres[chambreNum - 1].prix);
                    return;
                }
            }
            printf("Client non trouve pour cette reservation.\n");
            return;
        }
    }
    printf("Reservation non trouvee.\n");
}

int main()
{
    Chambre *chambres = NULL;
    Client *clients = NULL;
    Reservation *reservations = NULL;
    int nbChambres = 0, nbClients = 0, nbReservations = 0;

    int choix;
    do
    {
        printf("\nMenu Principal:\n");
        printf("1. Gerer les chambres\n");
        printf("2. Gerer les clients\n");
        printf("3. Gerer les reservations\n");
        printf("4. Generer une facture\n");
        printf("5. Quitter\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
        {
            int sousChoix;
            do
            {
                printf("\nMenu Chambres:\n");
                printf("1. Ajouter une chambre\n");
                printf("2. Modifier une chambre\n");
                printf("3. Consulter les chambres\n");
                printf("4. Supprimer une chambre\n");
                printf("5. classifier chambres\n");
                printf("6. Retour au menu principal\n");
                printf("Votre choix: ");
                scanf("%d", &sousChoix);

                switch (sousChoix)
                {
                case 1:
                    ajouterChambre(&chambres, &nbChambres);
                    break;
                case 2:
                    modifierChambre(chambres, nbChambres);
                    break;
                case 3:
                    consulterChambres(chambres, nbChambres);
                    break;
                case 4:
                    supprimerChambre(&chambres, &nbChambres);
                    break;
                case 5:
                    afficherChambresParType(chambres, nbChambres);
                    break;
                case 6:
                    break;
                default:
                    printf("Choix invalide\n");
                }
            }
            while (sousChoix != 6);
            break;
        }
        case 2:
        {
            int sousChoix;
            do
            {
                printf("\nMenu Clients:\n");
                printf("1. Ajouter un client\n");
                printf("2. Modifier un client\n");
                printf("3. Supprimer un client\n");
                printf("4. Consulter les clients\n");
                printf("5. Retour au menu principal\n");
                printf("Votre choix: ");
                scanf("%d", &sousChoix);

                switch (sousChoix)
                {
                case 1:
                    ajouterClient(&clients, &nbClients);
                    break;
                case 2:
                    modifierClient(clients, nbClients);
                    break;
                case 3:
                    supprimerClient(&clients, &nbClients, reservations, nbReservations);
                    break;
                case 4:
                    consulterClients(clients, nbClients);
                    break;
                case 5:
                    break;
                default:
                    printf("Choix invalide\n");
                }
            }
            while (sousChoix != 5);
            break;
        }
        case 3:
        {
            int sousChoix;
            do
            {
                printf("\nMenu Reservations:\n");
                printf("1. Creer une reservation\n");
                printf("2. Supprimer une reservation\n");
                printf("3. Consulter les reservations\n");
                printf("4. Retour au menu principal\n");
                printf("Votre choix: ");
                scanf("%d", &sousChoix);

                switch (sousChoix)
                {
                case 1:
                    creerReservation(&reservations, &nbReservations, chambres, nbChambres, clients, nbClients);
                    break;
                case 2:
                    supprimerReservation(&reservations, &nbReservations, chambres, nbChambres);
                    break;
                case 3:
                    consulterReservations(reservations, nbReservations, chambres);
                    break;
                case 4:
                    break;
                default:
                    printf("Choix invalide\n");
                }
            }
            while (sousChoix != 4);
            break;
        }
        case 4:
            genererFacture(reservations, nbReservations, chambres, clients);
            break;
        case 5:
            printf("Quitter le programme...\n");
            break;
        default:
            printf("Choix invalide\n");
        }
    }
    while (choix != 5);

    free(chambres);
    free(clients);
    free(reservations);

    return 0;
}
