#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Definindo o número máximo de territórios que poderam ser cadastrados */
#define max_territorios 5


/* Criando o struct para cada território */
struct territorio{
    char nome[30];
    char cor[10];
    int tropas;
};

/* Função para limpar o buffer de entrada */
void limparbuffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

}

int main(){
    struct territorio mapa[max_territorios];
    int totalTerritorios = 0;
    int opcao = 0;
    int i = 0;

    /* Utilização do while e switch para mostrar o menu e as opções disponíveis */
    do{
        printf("---- War | Territorios ----\n");
        printf("1 - Cadastrar Territorio\n");
        printf("2 - Visualizar Territorios\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        scanf("%d",&opcao);
        limparbuffer();

        switch (opcao){
            case 1: /* Cadastro de Território */
                if(totalTerritorios >= max_territorios){
                    printf("\nTodos os territorios foram cadastrados\n");
                }
                else{
                    printf("\n---- Cadastro de Territorio ----\n");
                    printf("Nome do Territorio: ");
                    fgets(mapa[totalTerritorios].nome,30,stdin);
                    printf("Cor do Territorio: ");
                    fgets(mapa[totalTerritorios].cor,10,stdin);
                    printf("Numero de tropas no Territorio: ");
                    scanf("%d",&mapa[totalTerritorios].tropas);
                    limparbuffer();
                    printf("\nTerritorio cadastrado com sucesso\n");
                    totalTerritorios++;
                }
                printf("Pressione Enter para continuar\n\n");
                getchar();
                break;

            case 2: /* Listar Territórios */
                if(totalTerritorios == 0){
                    printf("\n\nNenhum Territorio Cadastrado\n\n");
                }
                else{
                    printf("\n\n---- Territorios Cadastrados -----\n\n");
                    for(i=0;i<totalTerritorios;i++){
                        printf("Territorio %d\n",i+1);
                        printf("Nome: %s",mapa[i].nome);
                        printf("Cor: %s",mapa[i].cor);
                        printf("Tropas: %d\n\n",mapa[i].tropas);
                    }
                }
                printf("Pressione Enter para continuar");
                getchar();
                break;

            case 0: /* Finalizar o código */
                printf("Finalizando...");
                break;

            default: /* Evitar opções fora do escopo */
                printf("\nOpcao invalida!\n\n");
                break;
        }
    }while(opcao != 0);
}
