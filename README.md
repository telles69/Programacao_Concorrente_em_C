# Programacao_Concorrente_em_C

Este projeto é uma solução desenvolvida para um trabalho da disciplina de Sistemas Operacionais. O objetivo principal é processar uma grande lista de identificadores (IDs) de forma concorrente, simulando um cenário de enriquecimento de dados onde cada ID é consultado em uma API.

# Arquitetura do Sistema
A solução segue um modelo de dois processos, conforme especificado nos requisitos do trabalho:

p0 é o processo pai, responsável por iniciar a execução do processo p1 e aguardar sua finalização. Ao final, ele verifica se o processo filho terminou com sucesso.

# Como Compilar e Executar
É necessário ter um compilador C++, como o g++, instalado e configurado no ambiente.

A lista de ids já está gerada porém se precisar ser gerada novamente é só compilar o arquivo gerador.cpp com: 

g++ gerador.cpp -o gerador

e executar com

.\gerador 

Para executar o arquivo principal projeto é preciso compilar p1 e p0 com:

g++ p1.cpp -o p1.exe

g++ p0.cpp -o p0.exe

e executar p0 com:

.\p0.exe