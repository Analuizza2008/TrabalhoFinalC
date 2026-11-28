#include <stdio.h>
#include <string.h>
#include<locale.h>
#include<stdlib.h>

struct cadastro{
	int codigo;
	char nome[60];
	char disciplina[40];
	float nota;
};

FILE *arquivo;

void salvarArquivo(struct cadastro aluno[], int c){
	
	arquivo = fopen("registros.txt", "a");
	
	fprintf(arquivo, "%d;", aluno[c].codigo);
	fprintf(arquivo, "%s;", aluno[c].nome);
	fprintf(arquivo, "%s;", aluno[c].disciplina);
	fprintf(arquivo, "%.2f\n", aluno[c].nota);
	
	fclose(arquivo);
}

void cadastrarAluno(struct cadastro aluno[], int *c){
	int qtdAlunoCad; //Quantidade de alunos a serem cadastrados
	int i;
	
	printf("\nQuantos alunos quer cadastrar? ");
	while(scanf("%d", &qtdAlunoCad) != 1) {
		fflush(stdin);
		printf("\nQuantidade invalida! \nDigite novamente: ");
		printf("\nQuantos alunos quer cadastrar? ");
		scanf("%d", &qtdAlunoCad);
	}
        		
	for(i = 0; i < qtdAlunoCad;  i++, *c++){
        aluno[*c].codigo = *c;
        
        printf("\n%i%c Aluno:\n\n", i+1, 186);
        
        printf("Digite o nome do aluno: ");
        fscanf(stdin, "%s", aluno[*c].nome);
        fflush(stdin);
        
        printf("Digite a disciplina: ");
        scanf("%[^\n]s", aluno[*c].disciplina);
        fflush(stdin);
        
        printf("Qual é a nota do aluno na disciplina %s? ", aluno[*c].disciplina);
        scanf("%f", &aluno[*c].nota);
        fflush(stdin);
        
        system("cls");
        
        salvarArquivo(aluno, *c);
	}
}

void lerAquivo(struct cadastro aluno[], int *c){
	
	arquivo = fopen("registros.txt", "r");
	
	if(arquivo != NULL){
		char leitura[200];
		
		while(fgets(leitura, sizeof(leitura), arquivo) != NULL){
			sscanf(leitura, "%d;%[^;];%[^;];%f", &aluno[*c].codigo, aluno[*c].nome, aluno[*c].disciplina, &aluno[*c].nota);
			
			(*c)++;
		}
		fclose(arquivo);
	}else{
		printf("Não há registros salvos salvos\n\n");
	}
	
}

int main() {
	setlocale(LC_ALL, "Portuguese");
    int opc, i;
    int c = 1; //Codigos alunos
    
    struct cadastro aluno[100];
    
    lerAquivo(aluno, &c);
    
    do {
    	
    	printf("======= MENU =======\n");
    	printf("1 - Cadastrar aluno \n2 - Listar \n3 - Buscar \n4 - Alterar \n5 - Excluir \n6 - Gerar Relatório \n7 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opc);
        fflush(stdin);
        
        switch(opc){
        	case 1:
        		
        		cadastrarAluno(aluno, &c);
        		
        		break;
        	case 2:
        		
        		if(c == 1){
        			printf("\nNão há registros\n\n");
				}else {
					for(i = 1; i < c; i++){
						printf("\n%d\n", aluno[i].codigo);
						printf("%s\n", aluno[i].nome);
						printf("%s\n", aluno[i].disciplina);
						printf("%.2f\n", aluno[i].nota);
					}
				}
				
        		break;
        	case 3:
        		
        		break;
        	case 4:
        		
        		break;
        	case 5:
        		
        		break;
        	case 6:
        		
        		break;
        	case 7:
        		return 0;
        		break;
        	default:
        		printf("\nOpção inválida!\n\n");
		}
        
    } while(opc!=7);
}
