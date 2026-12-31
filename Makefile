PS5_PAYLOAD_SDK ?= /opt/ps5-payload-sdk
CC_PS5 = $(PS5_PAYLOAD_SDK)/bin/prospero-clang
VERSAO = 3.2
ELF = jaylu-attributes-restore_v$(VERSAO).elf
FONTES = src/nucleo.c src/lz4.c src/lz4hc.c
AVISOS = -Wall -Wextra -Wno-misleading-indentation -D_GNU_SOURCE

$(ELF): src/main.c $(FONTES) src/dados.S src/pagina.html dados/perfil-inicial.json src/nucleo.h src/pecas.h
	$(CC_PS5) -O2 $(AVISOS) -o $@ src/main.c $(FONTES) src/dados.S -lSceUserService -lpthread

src/pagina.html: src/pagina.modelo.html dados/nomes.js dados/rostos.json ferramentas/gera_pagina.py
	python3 ferramentas/gera_pagina.py

# ferramenta de linha de comando no computador, para testar o núcleo com uma cópia de um save
testes/teste: testes/teste.c $(FONTES) src/nucleo.h src/pecas.h
	cc -g -O1 -fsanitize=address,undefined $(AVISOS) -Isrc -o $@ testes/teste.c $(FONTES)

teste: testes/teste

limpar:
	rm -f jaylu-attributes-restore_v*.elf src/pagina.html testes/teste

.PHONY: teste limpar
