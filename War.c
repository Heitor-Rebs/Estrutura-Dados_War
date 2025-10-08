#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

/* Funão para ataque */
void atacar(struct territorio *atacante, struct territorio *defensor) {
    /* Gerando números aleatórios de 1 a 6 para ataque e defesa */
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("Dado atacante: %d | Dado defensor: %d\n", dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("**O atacante venceu a batalha!**\n\n");
       /* O atacante conquista o território */
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2; /* metade das tropas do atacante */
        atacante->tropas /= 2; /* atacante perde metade também */
    } else {
        printf("**O defensor resistiu ao ataque!**\n\n");
        atacante->tropas--; /* perde uma tropa */
    }
}

int main(){
    srand(time(NULL)); /* Inicializa gerador de números aleatórios */
    struct territorio *Territorio;
    struct ataque *Ataque;
    int totalTerritorios = 0;
    int opcao = 0;
    int i = 0, a = 0, d = 0;

    /* Cadastro de territorios com quantidade estipulada pelo usuario */
    printf("----Cadastrando Territorios----\n\n");
    while(totalTerritorios <=1){
        printf("Quantidade de territorios a serem cadstrados: ");
        scanf("%d", &totalTerritorios);
        limparbuffer();
        if (totalTerritorios <= 1) {
            printf("\n!!Quantidade invalida!!\n\n");
        }
    }

    /* Usando malloc para alocação dinâmica */
    Territorio = (struct territorio *) malloc(totalTerritorios * sizeof(struct territorio));

    for(i=0; i<totalTerritorios; i++)
    {
        printf("\n\n--Territorio %d\n\n",i+1);
        printf("Nome do Territorio: ");
        fgets(Territorio[i].nome,30,stdin);
        printf("Cor do Territorio: ");
        fgets(Territorio[i].cor,10,stdin);
        printf("Numero de tropas no Territorio: ");
        scanf("%d",&Territorio[i].tropas);
        limparbuffer();
        printf("\nTerritorio cadastrado com sucesso\n\n");
    }
    printf("Todos os territorios foram cadastrados\n");
    printf("Pressione Enter para continuar\n\n");
    getchar();

    /* Utilização do while e switch para mostrar o menu e as opções disponíveis */
    do{
        printf("---- War | Territorios ----\n");
        printf("1 - Visualizar Territorios\n");
        printf("2 - Simular Ataque\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        scanf("%d",&opcao);
        limparbuffer();

        switch (opcao){
            case 1: /* Mostrando todos os territórios */
                if(totalTerritorios == 0){
                    printf("\n\nNenhum Territorio Cadastrado\n\n");
                }
                else{
                    printf("\n\n---- Territorios Cadastrados -----\n\n");
                    for(i=0;i<totalTerritorios;i++){
                        printf("Territorio %d\n",i+1);
                        printf("Nome: %s",Territorio[i].nome);
                        printf("Cor: %s",Territorio[i].cor);
                        printf("Tropas: %d\n\n",Territorio[i].tropas);
                    }
                }
                printf("Pressione Enter para continuar");
                getchar();
                break;

            case 2: /* Simular ataque */
                printf("\n\n---- Simular Ataque -----\n\n");
                for(i=0; i<totalTerritorios; i++)
                {
                    printf("Territorio %d\n",i+1);
                    printf("Nome: %s",Territorio[i].nome);
                    printf("Cor: %s",Territorio[i].cor);
                    printf("Tropas: %d\n\n",Territorio[i].tropas);
                }
                /* Conferindo se o atacante tem número de tropas suficientes (>1) */
                do{
                    printf("Territorio atacante: ");
                    scanf("%d", &a);
                    if(Territorio[a].tropas <= 1){
                        printf("\n Territorio com numero de tropas insuficiente\n");
                        i = 0;
                    }else if(d > totalTerritorios){
                        printf("!!Numero de territorio invalido!!\n\n");
                        i = 0;
                    }else{
                        i = 1;
                    }

                }while(i == 0);

                /* Conferindo se o defensor não é uma opção inválida, é o mesmo território ou mesmo time do atacante */
                i = 0;
                do{
                    printf("Territorio defensor: ");
                    scanf("%d", &d);
                    if(d > totalTerritorios){
                        printf("!!Numero de territorio invalido!!\n\n");
                        i = 0;
                    }else if(d == a){
                        printf("!!O defensor nao pode ser igual ao atacante!!\n\n");
                        i = 0;
                    }else if(strcmp(Territorio[a - 1].cor, Territorio[d - 1].cor) == 0){
                        printf("!!O defensor nao pode ter a mesma cor do atacante!!\n\n");
                        i = 0;
                    }
                    else{
                        i = 1;
                    }
                }while(i == 0);

                atacar(&Territorio[a - 1], &Territorio[d - 1]);
                break;

            case 0: /* Finalizar o código */
                printf("Finalizando...");
                break;

            default: /* Evitar opções fora do escopo */
                printf("\nOpcao invalida!\n\n");
                break;
        }
    }while(opcao != 0);
    free(Territorio);
}

