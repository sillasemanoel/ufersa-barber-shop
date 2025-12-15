#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "barbearia.h"

void clearBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int isValidEmail(const char *email)
{
    return strlen(email) < 80 && strchr(email, '@') != NULL;
}

int login()
{
    char email[80], password[20];

    while (1)
    {
        printf("\n=== LOGIN BARBEARIA ===\n");
        printf("Email: ");
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = '\0';

        if (!isValidEmail(email))
        {
            printf("[ERRO] E-mail invalido. Tente novamente.\n");
            continue;
        }

        printf("Senha: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        if (strcmp(email, "admin@gmail.com") == 0 && strcmp(password, "admin") == 0)
        {
            printf("[SUCESSO] Login realizado!\n");
            return 1;
        }
        else
        {
            printf("[ERRO] Usuario ou senha invalida. Tente novamente.\n");
        }
    }
}

void welcomeMessage()
{
    printf("\n* BEM-VINDO AO SISTEMA BARBEARIA *\n");
}

void mainMenu()
{
    printf("\n=== MENU PRINCIPAL ===\n");
    printf("[1] Cadastrar Cliente\n");
    printf("[2] Listar Clientes\n");
    printf("[3] Editar Cliente\n");
    printf("[4] Excluir Cliente\n");
    printf("[5] Marcar Servico\n");
    printf("[6] Lista de Servicos\n");
    printf("[0] Sair\n");
}

void serviceMenu()
{
    printf("\n=== SERVICOS ===\n");
    printf("[1] Corte de Cabelo\n");
    printf("[2] Aparar Barba\n");
    printf("[3] Servico Completo\n");
    printf("[0] Cancelar\n");
}

void registerClient()
{
    FILE *file = fopen("clientes.txt", "a");
    if (!file)
    {
        printf("[ERRO] Nao foi possivel abrir o arquivo!\n");
        return;
    }

    Client client;
    client.id = getNextId();

    printf("\n=== CADASTRO CLIENTE ===\n");
    printf("Nome do Cliente: ");
    clearBuffer();
    fgets(client.name, sizeof(client.name), stdin);
    client.name[strcspn(client.name, "\n")] = '\0';

    printf("Idade: ");
    scanf("%d", &client.age);
    clearBuffer();

    fprintf(file, "%d;%s;%d\n", client.id, client.name, client.age);
    fclose(file);

    printf("[SUCESSO] Cliente cadastrado!\n", client.id);
}

void merge(Client arr[], int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    Client L[n1], R[n2];

    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0;
    j = 0;
    k = l;

    while (i < n1 && j < n2)
    {
        if (strcmp(L[i].name, R[j].name) <= 0)
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSortClients(Client arr[], int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;
        mergeSortClients(arr, l, m);
        mergeSortClients(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

void listClients()
{
    FILE *file = fopen("clientes.txt", "r");
    if (!file)
    {
        printf("[INFO] Nenhum cliente cadastrado.\n");
        return;
    }

    Client clients[100];
    int count = 0;
    while (fscanf(file, "%d;%49[^;];%d\n", &clients[count].id, clients[count].name, &clients[count].age) != EOF)
    {
        count++;
    }
    fclose(file);

    if (count == 0)
    {
        printf("[INFO] Nenhum cliente cadastrado.\n");
        return;
    }

    mergeSortClients(clients, 0, count - 1);

    printf("\n=== LISTA DE CLIENTES ===\n");
    printf("ID   | NOME                  | IDADE\n");
    printf("-----+-----------------------+------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-4d | %-21s | %d\n",
               clients[i].id, clients[i].name, clients[i].age);
    }
    printf("Total: %d clientes\n", count);
}

void editClient()
{
    FILE *file = fopen("clientes.txt", "r");
    if (!file)
    {
        printf("[ERRO] Nao foi possivel abrir o arquivo!\n");
        return;
    }

    Client clients[100];
    int count = 0;
    while (fscanf(file, "%d;%49[^;];%d\n", &clients[count].id, clients[count].name, &clients[count].age) != EOF)
    {
        count++;
    }
    fclose(file);

    printf("\n=== EDITAR CLIENTE ===\n");
    int searchId;
    printf("ID do cliente: ");
    scanf("%d", &searchId);
    clearBuffer();

    int found = 0;
    for (int i = 0; i < count; i++)
    {
        if (clients[i].id == searchId)
        {
            printf("Cliente: %s (ID: %d, Idade: %d)\n",
                   clients[i].name, clients[i].id, clients[i].age);

            printf("Novo nome: ");
            fgets(clients[i].name, sizeof(clients[i].name), stdin);
            clients[i].name[strcspn(clients[i].name, "\n")] = '\0';

            printf("Nova idade: ");
            scanf("%d", &clients[i].age);
            clearBuffer();

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("[ERRO] Cliente nao encontrado.\n");
        return;
    }

    file = fopen("clientes.txt", "w");
    for (int i = 0; i < count; i++)
    {
        fprintf(file, "%d;%s;%d\n", clients[i].id, clients[i].name, clients[i].age);
    }
    fclose(file);

    printf("[SUCESSO] Cliente atualizado!\n");
}

void deleteClient()
{
    FILE *file = fopen("clientes.txt", "r");
    if (!file)
    {
        printf("[ERRO] Nao foi possivel abrir o arquivo!\n");
        return;
    }

    Client clients[100];
    int count = 0;
    while (fscanf(file, "%d;%49[^;];%d\n", &clients[count].id, clients[count].name, &clients[count].age) != EOF)
    {
        count++;
    }
    fclose(file);

    printf("\n=== EXCLUIR CLIENTE ===\n");
    int searchId;
    printf("ID do cliente: ");
    scanf("%d", &searchId);
    clearBuffer();

    file = fopen("clientes.txt", "w");
    for (int i = 0; i < count; i++)
    {
        if (clients[i].id != searchId)
        {
            fprintf(file, "%d;%s;%d\n", clients[i].id, clients[i].name, clients[i].age);
        }
    }
    fclose(file);

    printf("[SUCESSO] Cliente excluido!\n");
}

char *findClientNameById(int id)
{
    static char name[50];
    FILE *file = fopen("clientes.txt", "r");
    if (!file)
    {
        strcpy(name, "Cliente nao encontrado");
        return name;
    }

    Client client;
    while (fscanf(file, "%d;%49[^;];%d\n", &client.id, client.name, &client.age) != EOF)
    {
        if (client.id == id)
        {
            strcpy(name, client.name);
            fclose(file);
            return name;
        }
    }
    fclose(file);
    strcpy(name, "Cliente nao encontrado");
    return name;
}

int getNextId()
{
    FILE *file = fopen("clientes.txt", "r");
    if (!file)
    {
        return 1;
    }

    int maxId = 0;
    Client client;
    while (fscanf(file, "%d;%49[^;];%d\n", &client.id, client.name, &client.age) != EOF)
    {
        if (client.id > maxId)
        {
            maxId = client.id;
        }
    }
    fclose(file);
    return maxId + 1;
}

void scheduleService()
{
    FILE *file = fopen("servicos.txt", "a");
    if (!file)
    {
        printf("[ERRO] Nao foi possivel abrir o arquivo!\n");
        return;
    }

    printf("\n=== MARCAR SERVICO ===\n");
    Service service;
    int clientId;
    printf("ID do cliente: ");
    scanf("%d", &clientId);
    clearBuffer();

    char *clientName = findClientNameById(clientId);
    if (strcmp(clientName, "Cliente nao encontrado") == 0)
    {
        printf("[ERRO] Cliente ID %d nao encontrado!\n", clientId);
        fclose(file);
        return;
    }

    printf("Cliente: %s\n", clientName);
    strcpy(service.clientName, clientName);

    int option;
    serviceMenu();
    printf("Servico: ");
    scanf("%d", &option);
    clearBuffer();

    switch (option)
    {
    case 1:
        strcpy(service.type, "Corte de Cabelo");
        break;
    case 2:
        strcpy(service.type, "Aparar Barba");
        break;
    case 3:
        strcpy(service.type, "Servico Completo");
        break;
    case 0:
        fclose(file);
        return;
    default:
        printf("[ERRO] Opcao invalida!\n");
        fclose(file);
        return;
    }

    printf("Data (DD/MM/AAAA): ");
    fgets(service.date, sizeof(service.date), stdin);
    service.date[strcspn(service.date, "\n")] = '\0';

    fprintf(file, "%s;%s;%s\n", service.clientName, service.type, service.date);
    fclose(file);

    printf("[SUCESSO] Servico agendado!\n");
}

void listServices()
{
    FILE *file = fopen("servicos.txt", "r");
    if (!file)
    {
        printf("[INFO] Nenhum servico registrado.\n");
        return;
    }

    printf("\n=== LISTA DE SERVICOS ===\n");
    printf("CLIENTE            | SERVICO          | DATA\n");
    printf("-------------------+------------------+-----------\n");

    Service service;
    int count = 0;
    while (fscanf(file, "%49[^;];%29[^;];%14[^\n]\n", service.clientName, service.type, service.date) != EOF)
    {
        printf("%-18s | %-16s | %s\n", service.clientName, service.type, service.date);
        count++;
    }

    fclose(file);

    if (count == 0)
    {
        printf("Nenhum servico encontrado.\n");
    }
    else
    {
        printf("Total: %d servicos\n", count);
    }
}

int main()
{
    if (!login())
        return 0;

    welcomeMessage();

    int option;
    do
    {
        mainMenu();
        printf("Escolha uma opcao: ");
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            registerClient();
            break;
        case 2:
            listClients();
            break;
        case 3:
            editClient();
            break;
        case 4:
            deleteClient();
            break;
        case 5:
            scheduleService();
            break;
        case 6:
            listServices();
            break;
        case 0:
            printf("\nObrigado por usar o sistema!\n");
            break;
        default:
            printf("[ERRO] Opcao invalida!\n");
            break;
        }

    } while (option != 0);

    return 0;
}