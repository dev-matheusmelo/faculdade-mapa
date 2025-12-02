#define NOME_DO_ARQUIVO "dados_acervo.bin"
#define TAMANHO_ACERVO 20

#define true 1

//---------------INCLUSÂO DAS BIBLIOTECAS ---------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
//--------------------------------------------------------

// -- struct livro para agrupar os dados em um objeto ---
struct Livro {
	int codigo;
	char titulo[50];
	char autor[30];
	char area[30];
	int ano;
	char editora[30];
};
//--------------------------------------------------------



// ------------------------------ PROTÓTIPO DAS FUNÇÕES -----------------------------------------------
void cadastrarLivros(struct Livro acervo[], int tamanho, int* elementos_usados_da_struct, FILE* arquivo);
void imprimirLivros(struct Livro acervo[], int tamanho, int* elementos_usados_da_struct);
void pesquisarLivro(struct Livro acervo[], int tamanho, int elementos_usados_da_struct);
void ordenarLivros(struct Livro acervo[], int tamanho, int elementos_usados_da_struct);

void imprimirLivro(struct Livro acervo[], int tamanho, int indice_do_livro);
void apagarLivro(struct Livro acervo[], int tamanho, int* elementos_usados_da_struct, FILE* arquivo);
int gerarCodigoBusca(struct Livro acervo[], int tamanho, int* elementos_usados_da_struct);
void limpar_buffer();
// -----------------------------------------------------------------------------------------------------



//---------------------------------------MAIN---------------------------------------------------------
int main() {
	setlocale(LC_ALL, "Portuguese_Brazil");//define o locale para funcionar caracteres como Ç e acentos

	srand(time(NULL)); // inicia a seed do fator randômico pela função time(NULL) que retorna o tempo do windows fazendo com que cada seed seja diferente em cada inicialização do programa

	struct Livro Livro_acervo[TAMANHO_ACERVO]; //vetor instanciado com tamanho definido pela const TAMANHO_ACERVO
	int elementos_usados_acervo = 0; // variável que determina quantos elementos foram usados do vetor struct


	//----------------- VERIFICA SE EXISTE E LÊ O ARQUIVO DE DADOS DO ACERVO -------------------------------
	FILE* acervo_arquivo; // define a variável do arquivo
	acervo_arquivo = fopen(NOME_DO_ARQUIVO, "rb"); // abre o arquivo com read binary
	if (acervo_arquivo == NULL) { // se o arquivo estiver vazio ou inexistente imprime uma mensagem pro usuario
		printf("Nenhum arquivo de dados encontrados, um novo será criado \n");
		system("PAUSE");
		system("cls");
	}
	else {
		printf("Lendo arquivo: %s \n", NOME_DO_ARQUIVO);
		size_t dados_lidos = fread(Livro_acervo, sizeof(struct Livro), TAMANHO_ACERVO, acervo_arquivo); //lê o arquivo o retorno para variável dados_lidos é a quantidade de dados lidos
		elementos_usados_acervo = dados_lidos; // atribui a variável com o valor de dados_lidos
		if (dados_lidos > 0) { // se a quantidade dados_lidos for maior que 0
			printf("dados lidos: %d \n", dados_lidos); //informa pro usuário quantos dados(livros) foram lidos
		}
		fclose(acervo_arquivo); // fecha o arquivo
		//imprimirLivros(Livro_acervo, TAMANHO_ACERVO, &elementos_usados_acervo);
		system("PAUSE");
		system("CLS");
	}
	//-----------------------------------------------------------------------------------------------------------


	//--------------------------------LOOP PRINCIPAL----------------------------------------------
	int opc = 0; // variavel que vai armazenar a opção escolhida do menu pela entrada do usuário
	while (opc != 6) {
		opc = 0; // atribui o valor 0 para resetar a variável em cada instancia do loop esperando por um novo valor pelo usuario

		//-----------------SAIDA DO MENU-------------------------------
		printf("[1]Cadastrar livro \n");
		printf("[2]Imprimir todos os livros \n");
		printf("[3]Pesquisar livro por código \n");
		printf("[4]Ordenar livro por ano de publicação \n");
		printf("[5]Apagar livro \n");
		printf("[6]Sair do programa \n");
		printf("opc:");
		//--------------------------------------------------------------
		scanf("%d", &opc); // recebe a entrada do usuario com a opção do menu
		fflush(stdin); // limpa o buffer
		limpar_buffer();
		//--------------------------------------------------------------

		//----------------CONDICIONA O VALOR DA VARIÁVEL OPC PELO SWITCH CASE------------------
		switch (opc) {
		case 1:
			system("cls");
			cadastrarLivros(Livro_acervo, TAMANHO_ACERVO, &elementos_usados_acervo, acervo_arquivo);
			break;
		case 2:
			system("cls");
			imprimirLivros(Livro_acervo, TAMANHO_ACERVO, &elementos_usados_acervo);
			break;
		case 3:
			system("cls");
			pesquisarLivro(Livro_acervo, TAMANHO_ACERVO, elementos_usados_acervo);
			break;
		case 4:
			ordenarLivros(Livro_acervo, TAMANHO_ACERVO, elementos_usados_acervo);
			system("cls");
			break;
		case 5:
			apagarLivro(Livro_acervo, TAMANHO_ACERVO, &elementos_usados_acervo, acervo_arquivo);
			break;
		case 6:
			system("cls");
			printf("Encerrando programa");
			break;
		default:
			printf("opcao invalida, tente novamente \n");
			system("PAUSE");
			system("cls");
			break;
		}
		//-------------------------------FIM DO SWITCH CASE -----------------------------------
	}
	//----------------------------------------FIM DO LOOP---------------------------------
	// fim do main()
}
//--------------------------------------------FIM DO MAIN----------------------------------------------


//-----------------------------------------FUNÇÕES INSTANCIADAS ABAIXO ----------------------------------------------------
void limpar_buffer() {
	int buffer;
	// Lê e descarta todos os caracteres até encontrar um '\n' ou o Fim do Arquivo (EOF)
	while ((buffer = getchar()) != '\n' && buffer != EOF) {

	}
}



int gerarCodigoBusca(struct Livro acervo[], int tamanho, int* elementos_usados_da_struct) {

	if (*elementos_usados_da_struct == 0) { // se não foi usado nenhum elemento da struct retorna um numero aleatorio pois nao existe nenhum para comparar
		return rand();
	}
	else {//caso exista elementos na struct ele verifica se ja gerou um numero que ja existe em dos elementos
		//----------------------------gera um número aleatório para o codigo de busca--------------------
		int bool_usado = 1;
		int numero_aleatorio = 0; //variavel inicializada para evitar lixo de memória
		while (bool_usado == 1) {
			numero_aleatorio = rand(); // gera um número aleatório em cada começo/recomeço do loop while
			for (int i = 0; i < *elementos_usados_da_struct; i++) { // percorre o vetor do acervo com um loop for
				if (acervo[i].codigo == numero_aleatorio) { // se existir algum livro com o mesmo código de busca do número gerado quebra o loop com break e recomeça de novo pelo while
					break; // quebra o loop for para recomeçar o loop while()
				}
				else {
					bool_usado = 0; // se o numero estiver disponível, atribui a variável bool_usado como 0 fazendo com que o while seja encerrado
				}
			}
		}
		//--------------------------------------------------------------------------------------------------
		return numero_aleatorio;
	}
}


void cadastrarLivros(struct Livro acervo[], int tamanho, int* elementos_usados_da_struct, FILE* arquivo) {
	//condição: se os elementos_usados_da_struct são menor que o TAMANHO_ACERVO é porque ainda tem elementos disponíveis para realizar um novo cadastro do livro
	if (*elementos_usados_da_struct < TAMANHO_ACERVO) {
		//---------instancia de variaveis locais que posteriormente irão ser enviadas para struct -------------
		int codigo = gerarCodigoBusca(acervo, TAMANHO_ACERVO, elementos_usados_da_struct); // variavel do codigodebusca instanciada recebendo um numero gerado por fator randômico pela função
		char titulo[50];
		char autor[30];
		char area[30];
		int ano = 0;
		char editora[30];
		//---------------------------------------------------------------------------

		//-----------PERGUNTA E RECEBE A ENTRADA DO USUÁRIO ATRIBUINDO A VARIÁVEL LOCAL DESTA FUNÇÃO -----------

		printf("Informe o título do livro: \n");
		scanf("%[^\n]", titulo);
		fflush(stdin);
		limpar_buffer();
		printf("Informe o autor do livro: \n");
		scanf("%[^\n]", autor);
		fflush(stdin);
		limpar_buffer();
		printf("Informe a área do livro: \n");
		scanf("%[^\n]", area);
		fflush(stdin);
		limpar_buffer();
		printf("Informe a editora do livro \n");
		scanf("%[^\n]", editora);
		fflush(stdin);
		limpar_buffer();
		while (true) {
			printf("Informe o ano do livro: \n");
			if (scanf("%d", &ano) == 1) {
				printf("ano validado \n");
				fflush(stdin);
				limpar_buffer();
				break;
			}
			else {
				printf("Erro ano digitado não é válido, use apenas números \n");
			}
			fflush(stdin);
			limpar_buffer();
		}



		//----------------ATRIBUI OS ELEMENTOS DA STRUCK COM AS VARIÁVEIS LOCAIS DESTA FUNCOES --------------
		strcpy(acervo[*elementos_usados_da_struct].titulo, titulo);
		strcpy(acervo[*elementos_usados_da_struct].autor, autor);
		strcpy(acervo[*elementos_usados_da_struct].area, area);
		strcpy(acervo[*elementos_usados_da_struct].editora, editora);
		acervo[*elementos_usados_da_struct].codigo = codigo;
		acervo[*elementos_usados_da_struct].ano = ano;
		//---------------------------------------------------------------------------------------------


		(*elementos_usados_da_struct)++; //aumenta o contador dos elementos que foram usados da struct


		//-------------------------SALVA NO ARQUIVO DE DADOS E IMPRIME O CÓDIGO DE BUSCA-----------------------
		arquivo = fopen(NOME_DO_ARQUIVO, "wb");
		if (arquivo == NULL) {
			printf("Erro ao abrir o arquivo para escrita no cadastro do livro \n");
		}
		else {
			fwrite(acervo, sizeof(struct Livro), (size_t)*elementos_usados_da_struct, arquivo);
			printf("Livro cadastrado com o código de busca: %d \n", codigo);
			fclose(arquivo);
		}
		//-----------------------------------------------------------------------------------------------------
		system("PAUSE");
		system("cls");
	}
	else { // se nao houver elementos disponíveis imprime uma mensagem para o usuário informando que o acervo está cheio
		printf("[ERROR] Arquivo de dados cheio TAMANHO_ACERVO=%d USADO=%d, necessário apagar algum livro \n", TAMANHO_ACERVO, *elementos_usados_da_struct);
		system("PAUSE");
		system("CLS");
	}
}


//----------------------------IMPRIME UM LIVRO INDIVIDUAL PELO ÍNDICE-----------------------
void imprimirLivro(struct Livro acervo[], int tamanho, int indice_do_livro) {
	printf("Livro codigo: %d \n", acervo[indice_do_livro].codigo);
	printf("Titulo: %s \n", acervo[indice_do_livro].titulo);
	printf("Autor: %s \n", acervo[indice_do_livro].autor);
	printf("Area: %s \n", acervo[indice_do_livro].area);
	printf("Editora: %s \n", acervo[indice_do_livro].editora);
	printf("Ano: %d \n", acervo[indice_do_livro].ano);
}
//-------------------------------------------------------------------------------------------


//--------------------IMPRIME TODOS OS LIVROS DA STRUCT--------------------------------------
void imprimirLivros(struct Livro acervo[], int tamanho, int* elementos_usados_da_struct) {
	printf("Livros cadastrados: %d \n", *elementos_usados_da_struct); //mostra quantos livros foram cadastrados

	//--------percorre o vetor com um loop for imprimindo livro por livro -----------
	for (int i = 0; i < *elementos_usados_da_struct; i++) {
		printf("\n");
		printf("Livro codigo: %d \n", acervo[i].codigo);
		printf("Titulo: %s \n", acervo[i].titulo);
		printf("Autor: %s \n", acervo[i].autor);
		printf("Area: %s \n", acervo[i].area);
		printf("Editora: %s \n", acervo[i].editora);
		printf("Ano: %d \n", acervo[i].ano);
	}
	//-------------------------------------------------------------------------------
	printf("\n");
	system("PAUSE");
	system("CLS");
}
//------------------------------------------------------------------------------------


//------------------------------PESQUISA LIVRO PELO CÓDIGO DE BUSCA-----------------------------------------------
void pesquisarLivro(struct Livro acervo[], int tamanho, int elementos_usados_da_struct) {

	//-----------------------PERGUNTA PRO USUÁRIO O CODIGO DE BUSCA E ARMAZENA NUMA VARIÁVEL------
	int codigoBusca = 0;
	while (true) {
		printf("Informe um código para buscar um livro: \n");
		if (scanf("%d", &codigoBusca) == 1) {
			printf("codigo validado \n");
			fflush(stdin);
			limpar_buffer();
			break;
		}
		else {
			printf("Codigo invalido use apenas números \n");
		}
		fflush(stdin);
		limpar_buffer();
	}
	//--------------------------------------------------------------------------------------------


	//--------------LOOP QUE PERCORRE O VETOR CONDICIONADO PELO CÓDIGO DE BUSCA-------------------------------------
	int encontrado = 0; //variável que atua como um boolean que diz se foi encontrado ou não o livro na struct pelo loop
	int i = 0; //variavel índice do loop
	while (i < elementos_usados_da_struct) {
		if (acervo[i].codigo == codigoBusca) {
			encontrado = 1; // atribui esta variável com o valor 1 caso o livro tenha sido encontrado
			break; // encerra o loop e para a busca pois o código já foi encontrado neste escopo
		}
		i++; // incrementa o índice do loop
	}
	//-----------------------------------------------------------------------------------------------------------------

	//----------CONDICIONA A VARIÁVEL "encontrado" E IMPRIME O LIVRO------------------------
	if (encontrado == 1) {
		imprimirLivro(acervo, TAMANHO_ACERVO, i);
	}
	else {
		printf("Livro nao encontrado, pelo código de busca: %d \n", codigoBusca);
	}

	system("PAUSE");
	system("CLS");
	//----------------------------------------------------------------------------------------
}
//----------------------------------------------------------------------------------------------------------

//----------------------ORDENA OS LIVROS EM ORDEM DECRESCENTE---------------------------
void ordenarLivros(struct Livro acervo[], int tamanho, int elementos_usados_da_struct) {

	//----------------PERCORRE O VETOR COM BUBBLESORT--------------
	for (int a = 0; a < elementos_usados_da_struct; a++) {
		for (int b = a + 1; b < elementos_usados_da_struct; b++) {
			struct Livro copia = acervo[a];
			if (acervo[a].ano < acervo[b].ano) { // alterar o sinal resulta em: "<" = ordem decrescente, ">" ordem crescente
				// --- inverte os dados(bubblesort) ---
				acervo[a] = acervo[b];
				acervo[b] = copia;
				//-------------------------------------
			}
		}
	}
	//---------------------------------------------------------------
	printf("Livros ordenados com sucesso \n");
	system("PAUSE");
	system("CLS");
}
//--------------------------------------------------------------------------------------


//-------------------------APAGA UM LIVRO ESCOLHIDO PELO USUÁRIO E REESCREVE O ARQUIVO E O VETOR------------------------------
void apagarLivro(struct Livro acervo[], int tamanho, int* elementos_usados_da_struct, FILE* arquivo) {
	if (*elementos_usados_da_struct > 0) {
		imprimirLivros(acervo, tamanho, elementos_usados_da_struct); // chama a funcao imprimirLivros para o usuario saber qual livro quer apagar
		printf("Livros cadastrados: %d/%d \n", *elementos_usados_da_struct, TAMANHO_ACERVO); //Informa quantos livros tem cadastrado

		//------------------------PERGUNTA PRO USUÁRIO O CODIGO DE BUSCA------------
		int codigo = 0;
		while (true) {
			printf("Informe o código de busca do livro que você deseja apagar \n");
			if (scanf("%d", &codigo) == 1) {
				printf("codigo validado \n");
				fflush(stdin);
				limpar_buffer();
				break;
			}
			else {
				printf("Codigo invalido, use apenas números \n");
			}
			fflush(stdin);
			limpar_buffer();
		}

		//--------------------------------------------------------------------------


		//----------------PERCORRE O VETOR DA STRUCT COM UM LOOP ATE ACHAR O ÍNDICE QUE CONTEM O CODIGO ----------------
		for (int i = 0; i < *elementos_usados_da_struct; i++) {
			if (acervo[i].codigo == codigo) { // se o código bater com o do índice da struct apaga o livro
				printf("Livro encontrado, apagando \n");
				system("PAUSE");
				system("CLS");
				//"apagar" aqui funciona assim, ele inverte os dados/atribui o índice da struct do codigo de busca pelo ultimo elemento da struct
				acervo[i] = acervo[*elementos_usados_da_struct - 1]; // inverte o índice pelo ultimo elemento da struct, se o elemento ja estiver no ultimo permanece o mesmo
				(*elementos_usados_da_struct)--; // diminui a variável para liberar uma posição da quantidade de elementos usados da struct

				//-----------abre o arquivo e reescreve os dados nele-------------------
				arquivo = fopen(NOME_DO_ARQUIVO, "wb");
				fwrite(acervo, sizeof(struct Livro), (size_t)*elementos_usados_da_struct, arquivo);
				fclose(arquivo);
				//--------------------------------------------------------------------------

				//-----------ABRE O ARQUIVO E REESCREVE O VETOR Livros_struct-----------------------------
				arquivo = fopen(NOME_DO_ARQUIVO, "rb");
				fread(acervo, sizeof(struct Livro), (size_t)*elementos_usados_da_struct, arquivo);
				fclose(arquivo);
				//----------------------------------------------------------------------------------------
				break;
			}
		}

		//-----------------------------------------------------------------------------------------------------------------
	}
	else {
		printf("Nenhum livro cadastrado para poder ser apagado, cadastre um livro primeiro \n");
		system("PAUSE");
		system("CLS");
	}
}
//-------------------------------------------------------------------------------------------------------------------------------


