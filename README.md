# Sistema de Gerenciamento de Barbearia

[![C](https://img.shields.io/badge/C-00599C?style=flat&logo=c&logoColor=white)](<https://en.wikipedia.org/wiki/C_(programming_language)>)
[![Windows](https://img.shields.io/badge/Windows-0078D6?style=flat&logo=windows&logoColor=white)](https://www.microsoft.com/windows)

> **Segunda Avaliação Prática de Algoritmos e Estruturas de Dados I**  
> Universidade Federal Rural do Semi-Árido (UFERSA)

## 📋 Descrição

Este projeto implementa um sistema completo de gerenciamento para barbearias em linguagem C, utilizando arquivos de texto para persistência de dados e structs para organização das informações. O sistema permite o cadastro de clientes, gerenciamento de serviços e agendamento de consultas com autenticação baseada em email.

## 🏗️ Estrutura de Dados

### Struct `Cliente`

```c
typedef struct {
    int id;
    char nome[50];
    int idade;
} Cliente;
```

### Struct `Servico`

```c
typedef struct {
    char nomeCliente[50];
    char tipo[30];
    char data[15];
} Servico;
```

## ⚙️ Funcionalidades

- **Sistema de Autenticação** - Validação de email e senha (admin@gmail.com / admin)
- **Cadastro de Clientes** - Registro com ID auto-incrementado
- **Listagem de Clientes** - Visualização em ordem alfabética (Merge Sort)
- **Edição de Clientes** - Atualização de dados existentes
- **Exclusão de Clientes** - Remoção do sistema
- **Agendamento de Serviços** - Marcação de consultas
- **Listagem de Serviços** - Visualização de consultas agendadas

## 💇 Tipos de Serviços

- **Corte de Cabelo** - Serviço tradicional de corte
- **Aparação de Barba** - Cuidado com barba e bigode
- **Serviço Completo** - Cabelo + barba (pacote completo)

## 🚀 Como Executar

### Pré-requisitos

- Compilador GCC
- Sistema Windows com bash

### Compilação

```bash
gcc barbearia.c -o output/barbearia.exe
```

### Execução

```bash
./output/barbearia.exe
```

## 🎯 Exemplo de Uso

```
=== LOGIN BARBEARIA ===
Email: admin@gmail.com
Senha: admin
[SUCESSO] Login realizado!

* BEM-VINDO AO SISTEMA DE BARBEARIA *

=== MENU PRINCIPAL ===
[1] Cadastrar Cliente
[2] Listar Clientes
[3] Editar Cliente
[4] Deletar Cliente
[5] Agendar Serviço
[6] Listar Serviços
[0] Sair
Escolha uma opção: 1

=== CADASTRO DE CLIENTE ===
Nome do Cliente: João Silva
Idade: 28
[SUCESSO] Cliente cadastrado!
```

## 📁 Estrutura do Projeto

```
barbearia/
├── barbearia.c         # Código-fonte principal
├── barbearia.h         # Arquivo de cabeçalho com structs e protótipos
├── README.md           # Documentação do projeto
└── output/
    ├── barbearia.exe   # Executável compilado
    ├── clientes.txt    # Banco de dados de clientes
    └── servicos.txt    # Banco de dados de serviços
```

## 🔧 Conceitos Aplicados

- **Structs**: Organização de dados relacionados (Cliente e Serviço)
- **Arquivos**: Persistência de dados com `fopen()`, `fprintf()`, `fscanf()`
- **Algoritmos de Ordenação**: Merge Sort para listagem alfabética
- **Validação de Dados**: Verificação de email e busca por ID
- **Gerenciamento de Memória**: Manipulação eficiente de strings
- **Interface de Usuário**: Menus interativos e navegação numérica
- **Sistema de ID**: Auto-incremento para identificação única
- **Modularização**: Separação em funções específicas

## 👨‍💻 Autor

**Sillas Emanoel Pessoa França**  
Universidade Federal Rural do Semi-Árido (UFERSA)

## 📚 Disciplina

**Laboratório de Algoritmos e Estruturas de Dados I**  
Professor: Reudismam Rolim de Sousa  
Segunda Avaliação Prática

---

_Este projeto demonstra a aplicação prática de conceitos de programação em C, focando no uso de arquivos, structs e algoritmos para resolver problemas de gerenciamento empresarial._
