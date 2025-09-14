// astros.h
// Definição da estrutura de astros
#ifndef ASTROS_H
#define ASTROS_H

#include <iostream>
#include <string>
using namespace std;

struct astro{
	bool ativo;
	int id;
	string nome;
	int nascimento;
	string principalFilme;
	string premiosRecebidos;
	
	
	
	void setId(const int &iden){
		id = iden;
	};
	void setNome(const string &no){
		nome = no;
	};
	void setNascimento (const int &nas){
		nascimento = nas;
	};
	void setPrincipalFilme(const string &pf){
		principalFilme = pf;
	};
	void setPremiosRecebidos(const string &pr){
		premiosRecebidos = pr;
	};

	void novo(const int &iden, const string &nm, const int &nasc, const string &pf, const string &pr){
		ativo = true;
		id = iden;
		nome = nm;
		nascimento = nasc;
		principalFilme = pf;
		premiosRecebidos = pr;
	};
		 
	
	void print(){
		cout<<"ID: "<< id
			<<"\t, Nome: "<< nome 
			<<"\t, Nascimento: "<< nascimento 
			<< "\t, Principal Filme: " << principalFilme
			<< "\t, Premios recebidos: " << premiosRecebidos
			/*<< "\t : " << "Situação: " << ativo*/ << endl;
	};
	astro nulo(){
		astro n={true, -1,"nulo",-1,"nulo","nulo"};
		return n;
	};
	bool astronulo(){
		if ( (id==-1) && (nome=="nulo") && (nascimento==-1) && (principalFilme=="nulo") && (premiosRecebidos=="nulo")){
			return true;
		}else{
			return false;
		}
	};
	int tamanho(astro v[]){
		int i=0;
		while (v[i].id != -1 && i<100000){
			i++;
		}
		return i;
	}
};




#endif





/*
Identificador (inteiro)
Nome (string com espaços)
Ano de nascimento (inteiro)
Principal filme (string com espaços)
Prêmios recebidos (string com espaços)
*/
