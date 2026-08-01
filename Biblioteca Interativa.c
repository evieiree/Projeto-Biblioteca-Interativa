#include <stdio.h>
#include <stdlib.h> // para exit(0)
#include <locale.h>


char livro[3][20];
char autor[3][20];

// Função para carregar dados do arquivo
void carregarArquivo() {
    FILE *arquivo;
    arquivo = fopen("biblioteca.dat", "rb"); // abre arquivo para leitura binária
    if (arquivo != NULL) {
        fread(livro, sizeof(char), sizeof(livro), arquivo); //possivel de alterar para seus respectivos tamanhos propriamente em bytes
        fread(autor, sizeof(char), sizeof(autor), arquivo);
        fclose(arquivo);
    } else {
        // arquivo não existe, cria vazio
        arquivo = fopen("biblioteca.dat", "wb");
        if (arquivo == NULL) {
            printf("Erro ao criar arquivo!\n");
            exit(0);
        }
        fclose(arquivo);
    }
}

// Função para salvar dados no arquivo
void salvarArquivo() {
    FILE *arquivo;
    arquivo = fopen("biblioteca.dat", "wb"); // abre para escrita binária
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para salvar!\n");
        exit(0);
    }
    fwrite(livro, sizeof(char), sizeof(livro), arquivo);
    fwrite(autor, sizeof(char), sizeof(autor), arquivo);
    fclose(arquivo);
}

int entradaDados(int opcao) {
    int i, controle;

    for(i = 0; i<3; i++) {
        printf("\nDigite o seu %d. livro (Substantivos nome com letra maiúscula)\n\n", i+1);
        scanf(" %19[^\n]", livro[i]);
        while ((controle = getchar()) != '\n' && controle != EOF); // garante que não haja overwrite

        printf("\nDigite o seu %d. autor (Substantivos nome com letra maiúscula)\n\n", i+1);
        scanf(" %19[^\n]", autor[i]);
        while ((controle = getchar()) != '\n' && controle != EOF); // garante que não haja overwrite
    }
    printf("\nCada livro de seu respectivo autor foi registrado com sucesso!\n"); // fazer IF
    salvarArquivo(); // salva no arquivo após entrada
    return 0;
}

int listagemDados(){
    int i;

    printf("\nListagem dos livros:\n\n");
    for(i = 0; i<3; i++) {
        printf("Livro %d: %s\n", i+1, livro[i]);
        printf("Autor: %s\n\n", autor[i]);
    }
}

int pesquisaLivro() {
    char pesquisaLocal[20];
    int linhas, colunas, controle;
    int contadorLivro = 0;

    printf("\nDigite o livro que quer buscar\n\n");
    scanf(" %19[^\n]", pesquisaLocal);
    while((controle = getchar()) != '\n');

    for(linhas = 0; linhas < 3; linhas++) {
        for(colunas = 0; colunas < 20; colunas++) {
            if(livro[linhas][colunas] == '\0' && pesquisaLocal[colunas] == '\0') {
                printf("\n------Livro: %s------\n", livro[linhas]);
                printf("------Autor: %s------\n", autor[linhas]);
                contadorLivro = 1;
                break;
            }
            if(livro[linhas][colunas] != pesquisaLocal[colunas]) {
                break;
            }
        }
        if(contadorLivro) break;
    }

    if(contadorLivro == 0) {
        printf("Falha na pesquisa: Livro não encontrado.");
    }
    return 0;
}

void pesquisaLetra() {
    char inicial, primeira;
    int i;
    int contadorAutor = 0, primeiraLetra = 0;

    printf("Digite a inicial do autor (maiúscula ou minúscula):\n\n");
    scanf(" %c", &inicial);
    getchar();

    if(inicial >= 'a' && inicial <= 'z') inicial -= 32;

    for(i = 0; i < 3; i++) {
        primeira = autor[i][primeiraLetra];
        if(primeira >= 'a' && primeira <= 'z') primeira -= 32;

        if(primeira == inicial) {
            if(contadorAutor == 0)
                printf("\nAutor(es) e livro(s) encontrado(s):\n\n");

            printf("------Autor: %s------\n", autor[i]);
            printf("------Livro: %s------\n\n", livro[i]);

            contadorAutor = 1;
        }
    }

    if(contadorAutor == 0) {
        printf("Nenhum autor encontrado.\n");
    }
}

void alterarDados() {
    char pesquisaLocal[20];
    int linhas, colunas, controle;
    int contadorLivro = 0;

    printf("\nDigite o nome completo do livro que deseja alterar:\n\n");
    scanf(" %19[^\n]", pesquisaLocal);
    while((controle = getchar()) != '\n');

    for(linhas = 0; linhas < 3; linhas++) {
        for(colunas = 0; colunas < 20; colunas++) {
            if(livro[linhas][colunas] == '\0' && pesquisaLocal[colunas] == '\0') {
                contadorLivro = 1;
                break;
            }
            if(livro[linhas][colunas] != pesquisaLocal[colunas]) break;
        }

        if(contadorLivro) {
            printf("\nLivro encontrado!\n");

            printf("\nDigite o novo nome do livro:\n");
            scanf(" %19[^\n]", livro[linhas]);
            while((controle = getchar()) != '\n');

            printf("\nDigite o novo nome do autor:\n");
            scanf(" %19[^\n]", autor[linhas]);
            while((controle = getchar()) != '\n');

            printf("\nDados atualizados com sucesso!\n");
            salvarArquivo(); // salva alterações
            break;
        }
    }

    if(contadorLivro == 0) {
        printf("\nLivro não encontrado. Nenhum dado alterado.\n");
    }
}

void excluirDados() {
    char pesquisaLocal[20], confirmacao;
    int linhas, colunas, controle;
    int contadorLivro = 0;

    printf("\nDigite o nome completo do livro que deseja excluir:\n\n");
    scanf(" %19[^\n]", pesquisaLocal);
    while((controle = getchar()) != '\n');

    for(linhas = 0; linhas < 3; linhas++) {
        for(colunas = 0; colunas < 20; colunas++) {
            if(livro[linhas][colunas] == '\0' && pesquisaLocal[colunas] == '\0') {
                contadorLivro = 1;
                break;
            }
            if(livro[linhas][colunas] != pesquisaLocal[colunas]) break;
        }

        if(contadorLivro) {
            printf("\nLivro encontrado!\n");
            printf("Tem certeza que deseja excluir este livro e autor? (S/N)\n\n");
            scanf(" %c", &confirmacao);
            while((controle = getchar()) != '\n');

            if(confirmacao == 'S' || confirmacao == 's') {
                for(colunas = 0; colunas < 20; colunas++){
                    livro[linhas][colunas] = '\0';
                    autor[linhas][colunas] = '\0';
                }
                printf("\nLivro e autor excluídos com sucesso!\n");
                salvarArquivo(); // salva exclusão
            } else {
                printf("\nExclusão cancelada.\n");
            }
            break;
        }
    }

    if(contadorLivro == 0) {
        printf("\nLivro não encontrado. Nenhum dado excluído.\n");
    }
}

char sairOuNao() {
    char decisao;
    int controle;

    printf("\nDeseja continuar operando? (S/N)\n\n");
    scanf("%c", &decisao);
    while((controle = getchar()) != '\n' && controle != EOF);

    return decisao;
}

int main(){

    setlocale(LC_ALL, "Portuguese");

    int opcao;
    char decidir;

    carregarArquivo(); // carrega dados do arquivo ao iniciar

    do{
        printf("--------------------------------------------------\n");
        printf("--------------------------------------------------\n");
        printf("-------------------BEM-VINDO!---------------------\n");
        printf("--------------------------------------------------\n");
        printf("------------ESCOLHA A OPÇÃO DESEJADA--------------\n");
        printf("---1: Entrar com nomes dos livros e dos autores---\n");
        printf("---2: Listagem dos dados inseridos----------------\n");
        printf("---3: Pesquisa e Listagem de livro específico-----\n");
        printf("---4: Pesquisa de autor pela 1. letra do nome-----\n");
        printf("---5: Alterar dados inseridos---------------------\n");
        printf("---6: Excluir dados inseridos---------------------\n");
        printf("---7: Sair----------------------------------------\n");
        printf("--------------------------------------------------\n\n");

        scanf("%d", &opcao);
        getchar();
        switch(opcao){
            case 1:
                entradaDados(opcao);
                break;
            case 2:
                listagemDados();
                break;
            case 3:
                pesquisaLivro();
                break;
            case 4:
                pesquisaLetra();
                break;
            case 5:
                alterarDados();
                break;
            case 6:
                excluirDados();
                break;
        }

        decidir = sairOuNao();
    }while(decidir == 'S' || decidir == 's');

    return 0;
}
