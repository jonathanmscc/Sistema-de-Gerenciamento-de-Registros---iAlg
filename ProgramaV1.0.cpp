/* 
|------------------------------------------------------|
|				Trabalho feito por:					   |
|													   |
| 	   Thales Maia Mendonça Negrão - (202411048)	   |
| 		Jonathan Martins Cabral - (202410859)		   |
| 	Gabriel Henrique Balbino de Souza - (202210582)	   |
|------------------------------------------------------|
*/	
#include <iostream>
#include "astros.h"// Header personalizado que contém a definição da estrutura "astro"
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstdio>
#include <functional>// Biblioteca para manipulação de funções como std::function
 
using namespace std;

bool abrirArquivo (string &nomearquivo, fstream &arquivo);
astro *carregarDados (fstream &arquivo, astro v[], int &tam, int &nAstros);
bool imprimirDados (astro vAstro[], int inicio=0, int fim=1000);
bool salvarArquivo (astro vAstro[], string nomeArquivo);
bool opAbrirArquivo (astro v[], string &nomeArquivo, fstream &arquivo);
bool menuOrdena (astro v[], int inicio, int fim);
astro *aumentarVetor(astro v[], int &tam, int n);
bool inserirAstro (astro v[], int &tam, int &nAstros);
bool apagarAstro (astro v[], int n = -1);
bool opImprimir (astro v[], int n);
bool compararPorId(const astro &a, const astro &b) {return a.id <= b.id;}
bool compararPorNome(const astro &a, const astro &b) {return a.nome <= b.nome;}
bool compararPorNascimento(const astro &a, const astro &b) {return a.nascimento <= b.nascimento;}
bool compararPorPremio(const astro &a, const astro &b) {return a.principalFilme <= b.principalFilme;}
bool compararPorPrime(const astro &a, const astro &b) {return a.premiosRecebidos <= b.premiosRecebidos;}
void trocar(astro &a, astro &b);
int particionar(astro arr[], int baixo, int alto, function<bool(const astro&, const astro&)> comparar);
void quicksort(astro arr[], int baixo, int alto, function<bool(const astro&, const astro&)> comparar);
bool ordenar(astro arr[], int baixo, int alto, int menu);
bool opProcura (astro v[], int tamanho, int idProcurado =-1);
/*
Foi implementada a busca binária, mas pelo modelo apresentado não seria possivel fazer uma busca 
binária para fatores que não estão ordenados ou sofrem ordenações diferentes.
Opção de não ordenar o vetor diferente de que o usuário deseja
*/
int buscaID(const astro registros[], int tamanho, int idProcurado);
int buscaNome(const astro v[], int tamanho, const string& nomeProcurado);
bool editar(astro v[]);


int main(){
	string nomeArquivo;
	fstream arq;
	char menu=1;
	int tam = 30, nAstros = 0;
	astro *vAstros = nullptr;
	
	abrirArquivo (nomeArquivo, arq);
	vAstros = carregarDados(arq, vAstros, tam, nAstros);
	//imprimirDados(vAstros);
	// Loop do menu principal
	while (menu!='q'){
	cin.ignore();
	cout << "q - Sair" << endl
		 << "1 - Carregar novo arquivo" << endl 
		 << "2 - Imprimir" << endl
		 << "3 - Ordenar lista" << endl
		 << "4 - Procurar Astro" << endl
		 << "5 - Adicionar Astro" << endl
		 << "6 - Editar Astro" << endl
		 << "7 - Removar Astro" << endl ;
		 cout << "Selecione uma opção: ";
		 cin>>menu;
		 system("clear||cls");// Limpa a tela após a seleção do menu
		 switch (menu){
			 case 'q': //Menu sair
				cout << "Tem Certeza que deseja sair? [s/n]: ";
				cin.ignore();
				cin >> menu;
				if (menu == 's'){
					cout << "Deseja salvar o arquivo?[s/n]: ";
					cin >> menu ;
					if (menu == 'n'){
						menu = 'q';
						break;
					}else{ //Salva o arquivo
						cout << "Digite o nome do arquivo: ";
						cin >> nomeArquivo;
						salvarArquivo (vAstros, nomeArquivo);
						menu = 'q';
					}	
				}
				else{
					menu = 1;
				}
				break;
			 case '1'://Carregar novo arquivo
				opAbrirArquivo(vAstros, nomeArquivo, arq);
				nAstros = 0;
				tam = 30;
				delete[] vAstros;
				vAstros = nullptr;
				vAstros = carregarDados(arq, vAstros, tam, nAstros);				
				break;
			 case '2'://Imprimir
				opImprimir(vAstros, nAstros);
				break;
			 case '3'://Ordenar lista
				menuOrdena (vAstros, 0 , nAstros);
				break;
			 case '4'://procurar astro
				opProcura(vAstros, nAstros);
				break;
			 case '5'://inserir novo astro
				inserirAstro(vAstros,tam, nAstros);
				break;
			 case '6'://editar um astro
				editar(vAstros);
				break;
			 case '7'://apagar um astro
				apagarAstro(vAstros);
				break;
			 default:
				break;
		 }
	}
	
	//limpar cash
	delete [] vAstros;
	arq.close();
	
	return 0;
};


	// Função para abrir o arquivo e verificar se foi aberto corretamente
bool abrirArquivo (string &nomearquivo, fstream &arquivo)
{
	do{		
		cout << "Digite o nome do arquivo para carregar: ";	
		cin >> nomearquivo;
		//nomearquivo = "dados.csv"; // opção de não digitar o nome do arquivo (descomentar linha e comentar linha anterior)
		arquivo.open(nomearquivo); //Abrir arquivo com novo nome
	if (arquivo.is_open()){ //Verifica arquivo valido
		system("clear||cls");
		return true;
	}else{
		system("clear||cls");
		cout << "erro ao ler o arquivo" << endl;	
	}
	}while (!arquivo.is_open());
	return false;
};

	//Função para trocar dois registros
void trocar(astro &a, astro &b) {
    astro temp = a;
    a = b;
    b = temp;
}

	// Função de partição genérica para Quicksort
int particionar(astro arr[], int baixo, int alto, function<bool(const astro&, const astro&)> comparar) {
    // Escolha o último elemento como pivô
    astro pivo = arr[alto];
    int i = baixo - 1;
    for (int j = baixo; j < alto; j++) {
        // Se o elemento atual é menor ou igual ao pivô, com base na função de comparação
        if (comparar(arr[j], pivo)) {
            i++;
            trocar(arr[i], arr[j]);
        }
    }
    trocar(arr[i + 1], arr[alto]);
    return i + 1;
}

	// Função Quicksort genérica
void quicksort(astro arr[], int baixo, int alto, function<bool(const astro&, const astro&)> comparar) {
    if (baixo < alto) {
        // Particiona o array
        int pi = particionar(arr, baixo, alto, comparar);
        // Ordena os elementos antes e depois da partição
        quicksort(arr, baixo, pi - 1, comparar);
        quicksort(arr, pi + 1, alto, comparar);
    }
}
	// Escolher o critério de ordenação
bool ordenar(astro arr[], int baixo, int alto, int menu)
{   

    function<bool(const astro&, const astro&)> comparar;

    switch (menu) {
        case 1:
            comparar = compararPorId;
            break;
        case 2:
            comparar = compararPorNome;
            break;
        case 3:
            comparar = compararPorNascimento;
            break;
        case 4:
            comparar = compararPorPremio;
            break;
        case 5:
            comparar = compararPorPrime;
            break;
        default:
            cout << "Escolha inválida." << endl;
            return 1;
    }
     quicksort(arr, 0, alto - 1, comparar);
     return 0;
 }

astro *carregarDados (fstream &arquivo, astro v[], int &tam, int &nAstros)
{
	delete[] v;

	v = new astro[tam];
	string dado, a;
	
    if (!arquivo.is_open()) {
        cout << "Erro ao abrir o arquivo." << endl;
        return v;
    }
	int i=0;
	arquivo.get();
	arquivo.get();
	arquivo.get();
	
	while (!arquivo.eof()){
		if (nAstros >= tam){
			v = aumentarVetor(v, tam, 10);	
		}	
			v[nAstros].ativo = true;
			getline(arquivo, dado, ';');
			stringstream(dado) >> v[i].id;
			getline(arquivo, v[i].nome, ';');
			getline(arquivo, dado, ';');
			stringstream(dado) >> v[i].nascimento ;
			getline(arquivo, v[i].principalFilme, ';');
			getline(arquivo, v[i].premiosRecebidos);
			i++;
			nAstros++;
	}
	nAstros--;
	v[nAstros] = v[0].nulo();
	
	return v;
};

bool imprimirDados (astro *vAstro, int inicio, int fim)
{
	for (int i=inicio; i<fim; i++){
		if (vAstro[i].id == -1){
			return true;
		}
	if (vAstro[i].ativo == true)
		vAstro[i].print();
	}
	return true;
};

bool salvarArquivo (astro vAstro[], string nomeArquivo)
{
	ofstream arquivo;
	arquivo.open(nomeArquivo);
	int i=0;
	while (!vAstro[i].astronulo()){
		if (vAstro[i].ativo == 1){
		arquivo << vAstro[i].id << ";"
				<< vAstro[i].nome << ";"
				<< vAstro[i].nascimento << ";"
				<< vAstro[i].principalFilme << ";"
				<< vAstro[i].premiosRecebidos << endl;
				i++;
			}
	}	
	arquivo.close();
	return true;
};

bool opAbrirArquivo (astro v[], string &nomeArquivo, fstream &arquivo)
{
	char entrada;
	string novoArquivo;
	cout << "Você selecionou a opção alterar arquivo, deseja Salvar o progresso atual?[s/n]: ";
	cin >> entrada;
	while(entrada!='s' || entrada!='n'){
	if (entrada == 's'){
		cout << "Digite o nome do arquivo para salvar : ";
		cin >> novoArquivo;
		salvarArquivo(v, novoArquivo);
		arquivo.close();
		abrirArquivo(nomeArquivo, arquivo);
		return true;
	}else if (entrada == 'n'){
		arquivo.close();
		abrirArquivo(nomeArquivo, arquivo);	
		return true;
	}
	}
	return false;
};

bool menuOrdena (astro v[], int inicio, int fim)
{
    int menu;
    cout << "Escolha o critério de ordenação:" << endl;
    cout << "1. ID" << endl;
    cout << "2. Nome" << endl;
    cout << "3. Nascimento" << endl;
    cout << "4. Principal fime" << endl;
    cout << "5. Premios recebidos" << endl;
    cin >> menu;
    system("clear||cls");
	ordenar(v, inicio, fim, menu);
	return 0;
}

astro *aumentarVetor(astro v[], int &tam, int n)
{
	astro *aux;
	aux = new astro[tam+n+1];
	for (int i=0; i<tam; i++)
	{
		aux[i] = v[i];
	}
	delete[] v;
	v = aux;
	tam+=n;
	return v;
};

bool inserirAstro (astro v[], int &tam, int &nAstros)
{
	int valor;
	string st;
	astro novo;
	if (nAstros >= tam){
	v = aumentarVetor(v, tam, 10);	
	}
	nAstros++;
		novo.id = nAstros;
	cout << "Digite o nome: ";
		cin.ignore();
		getline(cin,st);
		novo.nome = st;
	cout << "Digite nascimento: ";
		cin.ignore();
		cin >> valor;
		novo.nascimento = valor;
	cout << "Digite o Filme principal: ";
		cin.ignore();
		getline(cin,st);
		novo.principalFilme = st;
	cout << "Digite os premios recebidos: ";
		cin.ignore();
		getline(cin,st);
		novo.premiosRecebidos = st;	
	v[nAstros] = v[nAstros-1];
	v[nAstros-1] = novo;
	return 0;
}

bool apagarAstro (astro v[], int n)
{
	if (n == -1)
	{
	cout << "Digite a posição: ";
	cin >>n;
	}
	int max;
	max = v[0].tamanho(v);	
	if (n <= max)
	{
	cout << "Astro apagado" << endl;
	v[n].ativo = 0;
	return 0;
	}
	cout << "Astro não apagado" << endl;
	return 1;	
}

bool opImprimir (astro v[], int n)
{
	int menu=1;
	int inic, fim;
	string aux;
	
	while (menu != 0){	
	cout << "Selecio uma opção de impressão: " << endl
		 << "0 - Voltar ao menu" << endl
		 << "1 - Posição" << endl
		 << "2 - Lita Inteira" << endl
		 << "3 - Parte da lista" << endl;
		
		 cin >> menu;
		 switch (menu){
			case 0:
				system("clear||cls");
				break;
			case 1://posição
				cout << endl << "Digite a posição desejada: ";
				cin >> menu;
				if (menu >=0 && menu<=v[0].tamanho(v)){
				v[menu].print();
				}else{
					cout << "Dado inválido" << endl;
				}
				cin.ignore();
				break;
			case 2://Lista inteira
				imprimirDados(v, 0, n);
				break;
			case 3://Parte da lista
				cout << "Digite a posição de início e de fim: ";
				cin >> inic >> fim;
				if (inic >=0 && fim<=v[0].tamanho(v)){
				imprimirDados(v, inic, fim);
				}else{
					cout << "Dados Invalidos" << endl;
				}
				break;
			default :
				system("clear||cls");
				cout << "Opção errada tente novamente" << endl;
				break;
			
				
		 }
		 getchar();
		 system("clear||cls");
	 }
	
	return true;
}

int buscaID(const astro registros[], int tamanho, int idProcurado)
 {
    for (int i = 0; i < tamanho; ++i) {
        if (registros[i].id == idProcurado) {
            return i; 
        }
    }
    return -1;
}

bool opProcura (astro v[], int tamanho, int idProcurado)
{
	int menu;
	string str;
	cout << "Escolha o critério de busca: " << endl;
    cout << "1. ID" << endl;
    cout << "2. Nome" << endl;
    cout << "3. Nascimento" << endl;
    cin >> menu;

    switch (menu) {
        case 1:
			cout << "Digite o valor do ID para pesquisar: ";
			cin >> idProcurado;
			idProcurado =  buscaID(v, tamanho, idProcurado);
            break;
        case 2:
			cout << "Digite o nome para busca: ";
			cin >> str;
			idProcurado = buscaNome (v, tamanho, str);
            break;
        default:
            cout << "Escolha inválida." << endl;
            return 1;
    }
	
	if (idProcurado == -1)
	{
		cout << "ID não encontrado";
		return false;
	}else
	{
	cout << "O astro procurado encontra-se na posição " << idProcurado << endl;
	v[idProcurado].print();
	}
	return idProcurado;
}

int buscaNome(const astro v[], int tamanho, const string& nomeProcurado) 
{
    for (int i = 0; i < tamanho; ++i) {
        if (v[i].nome == nomeProcurado) {
            return i;
        }
    }
    return -1; // Nome não encontrado
}

bool editar(astro v[])
{
	int op, pos;
	string str;
	cout << "Digite a posição que deseja alterar: ";
	cin >> pos;
	if (pos >=0 && pos<= v[0].tamanho(v)){
		v[pos].print();
		
		cout << endl << "1 - nome" << endl
			 << "2 - nascimento" << endl
			 << "3 - Principal filme" << endl
			 << "4 - Prêmios recebidos" << endl
			 << "Digite a posição que deseja editar: ";
			cin >> op;
		switch (op){
			case 1://Nome
				cout << "Digite o novo nome: ";
				cin.ignore();
				getline(cin, str);
				v[pos].nome = str;
				system("clear||cls");
				break;
			case 2://Nascimento
				cout << "Digite o novo ano de nascimento: ";
				cin >> op;
				v[pos].nascimento = op;
				break;
			case 3://Premios recebidos
				cout << "Digite os prêmios recebidos: ";
				cin.ignore();
				getline(cin, str);
				v[pos].premiosRecebidos = str;
				break;
			default :
				system("clear||cls");
				cout << "Opção errada tente novamente" << endl;
				break;
		}
	}else{
		cout << "Dados incorreto" << endl;
	}

	return 0;
}


//end





