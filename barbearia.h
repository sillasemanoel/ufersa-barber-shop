#ifndef BARBEARIA_H
#define BARBEARIA_H

typedef struct
{
    int id;
    char name[50];
    int age;
} Client;

typedef struct
{
    char clientName[50];
    char type[30];
    char date[15];
} Service;

void clearBuffer();
int isValidEmail(const char *email);

int login();
void welcomeMessage();
void mainMenu();
void serviceMenu();

void registerClient();
void listClients();
void editClient();
void deleteClient();

int getNextId();
char *findClientNameById(int id);
void scheduleService();
void listServices();

#endif