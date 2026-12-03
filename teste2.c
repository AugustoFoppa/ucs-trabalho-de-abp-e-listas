
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * ESTRUTURAS
 */

typedef struct arvore_nodo {
    char nome[50];
    struct arvore_nodo *esq, *dir;
} arvore_nodo;

typedef struct lista_nodo {
    char nome[50];
    struct lista_nodo *prox;
    struct arvore_nodo *atleta;
} lista_nodo;


/*
 * FUNCOES AUXILIARES DA ARVORE
 */

// Conta a quantidade de atletas de uma arvore.
int contar_atletas_arvore(arvore_nodo *nodo) {
    if(nodo == NULL) {
        return 0;
    }

    return 1 + contar_atletas_arvore(nodo->esq)
             + contar_atletas_arvore(nodo->dir);
}


// Libera todos os nodos de uma arvore.
void liberar_arvore(arvore_nodo *nodo) {
    if(nodo == NULL) {
        return;
    }

    liberar_arvore(nodo->esq);
    liberar_arvore(nodo->dir);

    free(nodo);
}


// Percurso central a esquerda: A-Z.
void exibe_atletas_esporte_loop(arvore_nodo *nodo) {
    if(nodo == NULL) {
        return;
    }

    exibe_atletas_esporte_loop(nodo->esq);

    printf("%s - ", nodo->nome);

    exibe_atletas_esporte_loop(nodo->dir);
}


// Percurso central a direita: Z-A.
void exibe_atletas_esporte_inverso(arvore_nodo *nodo) {
    if(nodo == NULL) {
        return;
    }

    exibe_atletas_esporte_inverso(nodo->dir);

    printf("%s - ", nodo->nome);

    exibe_atletas_esporte_inverso(nodo->esq);
}


// Percurso prefixado: raiz, esquerda, direita.
void percurso_prefixado_loop(arvore_nodo *nodo) {
    if(nodo == NULL) {
        return;
    }

    printf("%s - ", nodo->nome);

    percurso_prefixado_loop(nodo->esq);
    percurso_prefixado_loop(nodo->dir);
}


/*
 * ESPORTES
 */

// Insere um esporte em ordem alfabetica.
void insere_esporte(lista_nodo **init, char esporte[]) {

    lista_nodo *ant = NULL;
    lista_nodo *aux = *init;

    while(aux != NULL && strcmp(aux->nome, esporte) < 0) {
        ant = aux;
        aux = aux->prox;
    }

    // Verifica se o esporte ja existe.
    if(aux != NULL && strcmp(aux->nome, esporte) == 0) {
        printf("\nEsse esporte ja esta cadastrado!\n");
        return;
    }

    lista_nodo *novo = (lista_nodo*) malloc(sizeof(lista_nodo));

    if(novo == NULL) {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    strcpy(novo->nome, esporte);
    novo->atleta = NULL;
    novo->prox = aux;

    if(ant == NULL) {
        *init = novo;
    } else {
        ant->prox = novo;
    }

    printf("\nEsporte inserido com sucesso!\n");
}


// Busca um esporte pelo nome.
lista_nodo* busca_esporte(lista_nodo *init, char esporte[]) {

    lista_nodo *aux = init;

    while(aux != NULL) {

        if(strcmp(aux->nome, esporte) == 0) {
            return aux;
        }

        aux = aux->prox;
    }

    printf("\nNenhum esporte encontrado com nome: %s\n", esporte);

    return NULL;
}


// Lista todos os esportes.
void listar_esportes(lista_nodo *init) {

    if(init == NULL) {
        printf("\nNenhum esporte cadastrado!\n");
        return;
    }

    printf("\nLista de esportes:\n");

    lista_nodo *aux = init;

    while(aux != NULL) {
        printf("%s - ", aux->nome);
        aux = aux->prox;
    }

    printf("\n");
}


// Consulta um esporte e sua quantidade de atletas.
void consulta_esporte(lista_nodo *init) {

    if(init == NULL) {
        printf("\nNenhum esporte cadastrado!\n");
        return;
    }

    lista_nodo *aux = init;
    int opcao;
    int contador = 1;

    // Exibe os esportes cadastrados.
    printf("\n===== ESPORTES CADASTRADOS =====\n");

    while(aux != NULL) {
        printf("%d - %s\n", contador, aux->nome);
        contador++;
        aux = aux->prox;
    }

    // Solicita a escolha do usuário.
    printf("\nEscolha o numero do esporte: ");
    scanf("%d", &opcao);

    // Verifica se a opção é válida.
    if(opcao < 1 || opcao >= contador) {
        printf("\nOpcao invalida!\n");
        return;
    }

    // Localiza o esporte escolhido.
    aux = init;

    for(int i = 1; i < opcao; i++) {
        aux = aux->prox;
    }

    // Conta e exibe a quantidade de atletas.
    int total = contar_atletas_arvore(aux->atleta);

    printf("\nEsporte: %s\n", aux->nome);
    printf("Quantidade de atletas: %d\n", total);
}


// Remove um esporte escolhido pelo usuario.
void remove_esporte(lista_nodo **init) {

    if(*init == NULL) {
        printf("\nNenhum esporte cadastrado!\n");
        return;
    }

    lista_nodo *aux = *init;
    lista_nodo *ant = NULL;

    int opcao;
    int contador = 1;

    // Exibe os esportes cadastrados.
    printf("\n===== ESPORTES CADASTRADOS =====\n");

    while(aux != NULL) {
        printf("%d - %s\n", contador, aux->nome);
        contador++;
        aux = aux->prox;
    }

    // Solicita a escolha do usuario.
    printf("\nEscolha o numero do esporte que deseja remover: ");
    scanf("%d", &opcao);

    // Verifica se a opcao e valida.
    if(opcao < 1 || opcao >= contador) {
        printf("\nOpcao invalida!\n");
        return;
    }

    // Localiza o esporte escolhido.
    aux = *init;

    for(int i = 1; i < opcao; i++) {
        ant = aux;
        aux = aux->prox;
    }

    // Libera todos os atletas do esporte.
    liberar_arvore(aux->atleta);

    // Remove o esporte da lista.
    if(ant == NULL) {
        *init = aux->prox;
    } else {
        ant->prox = aux->prox;
    }

    free(aux);

    printf("\nEsporte removido com sucesso!\n");
}

/*
 * ATLETAS
 */


// Insere um atleta em um esporte.
void insere_atleta(lista_nodo *init, char nome_esporte[],
                   char nome_atleta[]) {

    lista_nodo *esporte = busca_esporte(init, nome_esporte);

    if(esporte == NULL) {
        return;
    }

    arvore_nodo *atleta = (arvore_nodo*) malloc(sizeof(arvore_nodo));

    if(atleta == NULL) {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    strcpy(atleta->nome, nome_atleta);
    atleta->dir = NULL;
    atleta->esq = NULL;

    if(esporte->atleta == NULL) {
        esporte->atleta = atleta;

        printf("\nAtleta inserido com sucesso!\n");
        return;
    }

    arvore_nodo *aux = esporte->atleta;

    while(aux != NULL) {

        if(strcmp(atleta->nome, aux->nome) < 0) {

            if(aux->esq == NULL) {
                aux->esq = atleta;

                printf("\nAtleta inserido com sucesso!\n");
                return;
            }

            aux = aux->esq;
            continue;
        }

        if(strcmp(atleta->nome, aux->nome) > 0) {

            if(aux->dir == NULL) {
                aux->dir = atleta;

                printf("\nAtleta inserido com sucesso!\n");
                return;
            }

            aux = aux->dir;
            continue;
        }

        printf("\nEsse esporte ja contem esse atleta!\n");

        free(atleta);
        return;
    }
}


// Retorna o numero total de atletas.
void total_atletas(lista_nodo *init) {

    int total = 0;

    lista_nodo *aux = init;

    while(aux != NULL) {

        total += contar_atletas_arvore(aux->atleta);

        aux = aux->prox;
    }

    printf("\nTotal de atletas cadastrados: %d\n", total);
}


// Total de atletas por esporte em ordem decrescente.
void total_atletas_ordenado(lista_nodo *init) {

    int quantidade = 0;

    lista_nodo *aux = init;

    // Conta a quantidade de esportes.
    while(aux != NULL) {
        quantidade++;
        aux = aux->prox;
    }

    if(quantidade == 0) {
        printf("\nNenhum esporte cadastrado!\n");
        return;
    }

    // Cria vetor de ponteiros para os esportes.
    lista_nodo **vetor = (lista_nodo**) malloc(
        quantidade * sizeof(lista_nodo*)
    );

    if(vetor == NULL) {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    aux = init;

    for(int i = 0; i < quantidade; i++) {
        vetor[i] = aux;
        aux = aux->prox;
    }

    // Ordena pela quantidade de atletas.
    for(int i = 0; i < quantidade - 1; i++) {

        for(int j = 0; j < quantidade - i - 1; j++) {

            int total1 = contar_atletas_arvore(vetor[j]->atleta);

            int total2 = contar_atletas_arvore(vetor[j + 1]->atleta);

            if(total1 < total2) {

                lista_nodo *temp = vetor[j];

                vetor[j] = vetor[j + 1];

                vetor[j + 1] = temp;
            }
        }
    }

    printf("\nTotal de atletas por esporte:\n");

    for(int i = 0; i < quantidade; i++) {

        printf("%s: %d atletas\n",
               vetor[i]->nome,
               contar_atletas_arvore(vetor[i]->atleta));
    }

    free(vetor);
}


// Percorre a arvore e guarda os nomes no vetor.
void coleta_atletas(arvore_nodo *nodo, char **vetor, int *posicao) {

    if(nodo == NULL) {
        return;
    }

    coleta_atletas(nodo->esq, vetor, posicao);

    vetor[*posicao] = nodo->nome;

    (*posicao)++;

    coleta_atletas(nodo->dir, vetor, posicao);
}


// Ordena os nomes em ordem alfabetica.
void ordena_nomes(char **vetor, int total) {

    for(int i = 1; i < total; i++) {

        char *chave = vetor[i];

        int j = i - 1;

        while(j >= 0 && strcmp(vetor[j], chave) > 0) {

            vetor[j + 1] = vetor[j];

            j--;
        }

        vetor[j + 1] = chave;
    }
}


// Exibe todos os atletas em A-Z ou Z-A.
void exibe_atletas_total(lista_nodo *init) {

    int total = 0;

    lista_nodo *aux = init;

    // Calcula o total de atletas.
    while(aux != NULL) {

        total += contar_atletas_arvore(aux->atleta);

        aux = aux->prox;
    }

    if(total == 0) {
        printf("\nNao existem atletas cadastrados!\n");
        return;
    }

    int ordem;

    printf("\n1 - Ordem alfabetica (A-Z)\n");
    printf("2 - Ordem inversa (Z-A)\n");
    printf("Escolha: ");

    scanf("%d", &ordem);

    if(ordem != 1 && ordem != 2) {
        printf("\nOpcao invalida!\n");
        return;
    }

    // Aloca vetor para armazenar os nomes.
    char **vetor = (char**) malloc(total * sizeof(char*));

    if(vetor == NULL) {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    int posicao = 0;

    aux = init;

    while(aux != NULL) {

        coleta_atletas(aux->atleta, vetor, &posicao);

        aux = aux->prox;
    }

    ordena_nomes(vetor, total);

    printf("\nLista de todos os atletas:\n");

    if(ordem == 1) {

        for(int i = 0; i < total; i++) {
            printf("%s - ", vetor[i]);
        }

    } else {

        for(int i = total - 1; i >= 0; i--) {
            printf("%s - ", vetor[i]);
        }
    }

    printf("\n");

    free(vetor);
}


// Exibe os atletas de um esporte em A-Z ou Z-A.
void exibe_atletas_esporte(lista_nodo *init, char nome_esporte[]) {

    lista_nodo *esporte = busca_esporte(init, nome_esporte);

    if(esporte == NULL) {
        return;
    }

    if(esporte->atleta == NULL) {
        printf("\nEsse esporte nao possui nenhum atleta!\n");
        return;
    }

    int ordem;

    printf("\n1 - Ordem alfabetica (A-Z)\n");
    printf("2 - Ordem inversa (Z-A)\n");
    printf("Escolha: ");

    scanf("%d", &ordem);

    printf("\nLista de atletas: ");

    if(ordem == 1) {

        exibe_atletas_esporte_loop(esporte->atleta);

    } else if(ordem == 2) {

        exibe_atletas_esporte_inverso(esporte->atleta);

    } else {

        printf("\nOpcao invalida!\n");
        return;
    }

    printf("\n");
}


// Exibe os atletas em percurso prefixado.
void percurso_prefixado(lista_nodo *init, char esporte[]) {

    lista_nodo *aux = busca_esporte(init, esporte);

    if(aux == NULL) {
        return;
    }

    if(aux->atleta == NULL) {
        printf("\nEsse esporte nao possui atletas!\n");
        return;
    }

    printf("\nPercurso prefixado: ");

    percurso_prefixado_loop(aux->atleta);

    printf("\n");
}


/*
 * REMOCAO DE ATLETAS DA ABP
 */


// Retira o menor nodo de uma arvore.
arvore_nodo* remove_menor(arvore_nodo **raiz) {

    if((*raiz)->esq == NULL) {

        arvore_nodo *menor = *raiz;

        *raiz = menor->dir;

        menor->dir = NULL;

        return menor;
    }

    return remove_menor(&(*raiz)->esq);
}


// Remove um atleta da ABP.
arvore_nodo* remove_atleta_arvore(arvore_nodo *raiz,
                                  char atleta[], int *removido) {

    if(raiz == NULL) {
        return NULL;
    }

    int resultado = strcmp(atleta, raiz->nome);

    if(resultado < 0) {

        raiz->esq = remove_atleta_arvore(
            raiz->esq, atleta, removido
        );

    } else if(resultado > 0) {

        raiz->dir = remove_atleta_arvore(
            raiz->dir, atleta, removido
        );

    } else {

        *removido = 1;

        // Caso 1: nodo sem filhos.
        if(raiz->esq == NULL && raiz->dir == NULL) {

            free(raiz);

            return NULL;
        }

        // Caso 2: possui apenas filho direito.
        if(raiz->esq == NULL) {

            arvore_nodo *aux = raiz->dir;

            free(raiz);

            return aux;
        }

        // Caso 2: possui apenas filho esquerdo.
        if(raiz->dir == NULL) {

            arvore_nodo *aux = raiz->esq;

            free(raiz);

            return aux;
        }

        // Caso 3: possui dois filhos.
        arvore_nodo *sucessor = remove_menor(&raiz->dir);

        strcpy(raiz->nome, sucessor->nome);

        free(sucessor);
    }

    return raiz;
}


// Remove um atleta de um esporte especifico.
void remove_atleta(lista_nodo *init, char esporte[],
                   char atleta[]) {

    lista_nodo *aux = busca_esporte(init, esporte);

    if(aux == NULL) {
        return;
    }

    int removido = 0;

    aux->atleta = remove_atleta_arvore(
        aux->atleta, atleta, &removido
    );

    if(removido) {
        printf("\nAtleta removido com sucesso!\n");
    } else {
        printf("\nAtleta nao encontrado nesse esporte!\n");
    }
}


/*
 * LIBERACAO DE TODA A MEMORIA
 */


void liberar_esportes(lista_nodo **init) {

    while(*init != NULL) {

        lista_nodo *aux = *init;

        *init = (*init)->prox;

        liberar_arvore(aux->atleta);

        free(aux);
    }
}


/*
 * MENU PRINCIPAL
 */


int main() {

    printf("\n\nInicializando Sistema!!!\n\n");

    lista_nodo *esportes = NULL;

    int acao = 0;

    while(1) {

        printf("\nOperacoes:\n");

        printf("0 - Sair\n");
        printf("1 - Inserir Esporte\n");
        printf("2 - Listar Esportes\n");
        printf("3 - Consultar Esporte\n");
        printf("4 - Remover Esporte\n");
        printf("6 - Inserir Atleta\n");
        printf("7 - Total Atletas\n");
        printf("8 - Total Atletas Ordenado\n");
        printf("9 - Exibe Atletas Total\n");
        printf("10 - Exibe Atletas Esporte\n");
        printf("11 - Percurso Prefixado\n");
        printf("12 - Remover Atleta\n");

        printf("Acao: ");

        if(scanf("%d", &acao) != 1) {
            printf("\nEntrada invalida!\n");
            liberar_esportes(&esportes);
            return 1;
        }

        char nome_esporte[50];
        char nome_atleta[50];

        switch(acao) {

            case 0:

                printf("\n\nFinalizando sistema!!!\n\n");

                liberar_esportes(&esportes);

                return 0;


            case 1:

                printf("\nNome do Esporte: ");

                scanf("%49s", nome_esporte);

                insere_esporte(&esportes, nome_esporte);

                break;


            case 2:

                listar_esportes(esportes);

                break;


           case 3:

                consulta_esporte(esportes);

                break;

            case 4:

                remove_esporte(&esportes);

                break;

            case 6:

                printf("\nNome do Esporte: ");

                scanf("%49s", nome_esporte);

                printf("Nome do Atleta: ");

                scanf("%49s", nome_atleta);

                insere_atleta(esportes, nome_esporte, nome_atleta);

                break;


            case 7:

                total_atletas(esportes);

                break;


            case 8:

                total_atletas_ordenado(esportes);

                break;


            case 9:

                exibe_atletas_total(esportes);

                break;


            case 10:

                printf("\nNome do Esporte: ");

                scanf("%49s", nome_esporte);

                exibe_atletas_esporte(esportes, nome_esporte);

                break;


            case 11:

                printf("\nNome do Esporte: ");

                scanf("%49s", nome_esporte);

                percurso_prefixado(esportes, nome_esporte);

                break;


            case 12:

                printf("\nNome do Esporte: ");

                scanf("%49s", nome_esporte);

                printf("Nome do Atleta: ");

                scanf("%49s", nome_atleta);

                remove_atleta(esportes, nome_esporte, nome_atleta);

                break;


            default:

                printf("\nOpcao invalida!\n");

                break;
        }
    }

    return 0;
}
