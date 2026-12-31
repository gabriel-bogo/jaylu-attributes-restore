<h1 align="center">JayLu Attributes Restore</h1>

<p align="center">
  <strong>Guarde o visual e os atributos da Lucia e do Jason no GTA VI de PS5 e restaure quando quiser, pelo navegador.</strong><br>
  JayLu = Jason + Lucia
</p>

<p align="center">
  <code>PPSA01547</code> &nbsp;&middot;&nbsp;
  <code>v01.003.001</code> &nbsp;&middot;&nbsp;
  <code>PS5 desbloqueado</code> &nbsp;&middot;&nbsp;
  <code>requer Garlic SaveMgr</code>
</p>

<p align="center">
  <a href="../../releases/latest"><img src="https://img.shields.io/github/v/release/gabriel-bogo/jaylu-attributes-restore?label=vers%C3%A3o&color=ff5c9c" alt="Última versão"></a>
  <a href="../../releases"><img src="https://img.shields.io/github/downloads/gabriel-bogo/jaylu-attributes-restore/total?label=downloads&color=ffb05c" alt="Downloads"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/licen%C3%A7a-GPL%20v3-5b3a78" alt="Licença GPL v3"></a>
</p>

<p align="center"><a href="README.en.md">English</a> &nbsp;&middot;&nbsp; <a href="../../releases/latest">Baixar</a> &nbsp;&middot;&nbsp; <a href="#instalação">Instalar</a> &nbsp;&middot;&nbsp; <a href="#como-usar">Usar</a> &nbsp;&middot;&nbsp; <a href="#solução-de-problemas">Problemas</a></p>

<p align="center">
  <img src="docs/painel.png" width="250" alt="Tela principal: slot escolhido, Lucia, Jason, relacionamento e perfil criminal">
  <img src="docs/confirmar.png" width="250" alt="Confirmação com a lista do que será restaurado">
  <img src="docs/detalhe.png" width="250" alt="Comparação entre o save e o padrão, item por item">
</p>

---

> [!IMPORTANT]
> **O [Garlic SaveMgr](https://github.com/earthonion/garlic-savemgr) é obrigatório.** O JayLu não abre o save sozinho: é o Garlic que descriptografa, monta e fecha o save no console. Ele precisa estar **instalado e aberto** (porta 8082) antes de você usar o JayLu. Sem ele, o painel abre, mas não lê nem altera nada.

> [!WARNING]
> **Guarde uma cópia dos seus saves fora do console antes de começar.** O JayLu faz backup sozinho antes de cada gravação, mas mexer em save sempre tem risco. Use por sua conta, só no modo história e sem conectar o console à PSN.

## Índice

- [O que é](#o-que-é)
- [Recursos](#recursos)
- [Tudo o que ele guarda e restaura](#tudo-o-que-ele-guarda-e-restaura)
- [Requisitos](#requisitos)
- [Compatibilidade](#compatibilidade)
- [Instalação](#instalação)
- [Como usar](#como-usar)
- [As telas](#as-telas)
- [Como ele protege o save](#como-ele-protege-o-save)
- [Limites conhecidos](#limites-conhecidos)
- [Solução de problemas](#solução-de-problemas)
- [Perguntas frequentes](#perguntas-frequentes)
- [Níveis e pontuações](#níveis-e-pontuações)
- [Arquivos no console](#arquivos-no-console)
- [Compilar](#compilar)
- [Créditos](#créditos)
- [Licença](#licença)

## O que é

No GTA VI, o corpo, as habilidades, o relacionamento e o perfil criminal dos personagens mudam conforme você joga. Quem deixa a Lucia e o Jason do jeito que gosta acaba perdendo parte disso com o tempo, ou precisa refazer tudo num editor de save a cada vez.

O JayLu resolve isso dentro do próprio PS5. Você deixa os personagens como quer, toca em **Guardar**, e esse vira o seu **padrão**. Quando algo mudar, você abre o painel no celular, vê o que está diferente e toca em **Restaurar**. Só os itens que você marcou voltam. Missões, dinheiro, carros, mapa e o resto do progresso não são tocados.

```mermaid
flowchart LR
  A[Celular ou PC<br>navegador] -->|porta 8095| B[JayLu<br>no PS5]
  B -->|porta 8082| C[Garlic SaveMgr<br>no PS5]
  C --> D[(Save do<br>GTA VI)]
  B --> E[(Seu padrão<br>e os backups)]
```

Tudo acontece no console e na sua rede. Não precisa de PC, de pendrive nem de internet.

## Recursos

- **Restaurar por item e por personagem**: cada atributo tem a sua caixinha. Dá para restaurar só as tatuagens do Jason, ou só o corpo da Lucia, sem mexer em mais nada.
- **Guardar por item**: gostou do cabelo novo? Marque só o cabelo e guarde. O resto do seu padrão fica como estava.
- **Comparação completa**: mostra lado a lado o que está no save e o que está no padrão, com o que mudou em destaque. Inclui cada controle do corpo.
- **Marcar o que mudou**: um toque marca tudo o que está diferente do padrão.
- **Todos os slots**: lista os seus saves manuais com nome da missão, porcentagem, data, hora e o rosto de cada personagem.
- **Nome do rosto**: reconhece mais de 1.300 rostos do jogo e mostra quem está em uso (Lucia, Mandy, Vicki, figurantes e outros).
- **Relacionamento e perfil criminal como no jogo**: coração entre os dois personagens e o perfil de cada um embaixo da foto, com nome do nível e pontuação.
- **Um padrão por usuário**: cada usuário do PS5 tem o seu. O JayLu só vê os saves de quem está ativo no console.
- **Voltar ao padrão anterior**: guardou por engano? Um botão desfaz.
- **Fotos e fundo**: você pode pôr as suas capturas como foto dos personagens e fundo do topo. Elas ficam só no console.
- **Backup antes de cada gravação** e conferência depois. Veja [como ele protege o save](#como-ele-protege-o-save).

## Tudo o que ele guarda e restaura

### Dos dois juntos

| Item | O que inclui |
|---|---|
| **Relacionamento** | pontos (0 a 100) e nível (1 a 4) |

### De cada personagem

| Item | Lucia | Jason | O que inclui |
|---|:---:|:---:|---|
| **Perfil criminal** | ✔ | ✔ | pontuação (-100 a 10) e ponto de ruptura (0 a 3) |
| **Rosto e pele** | ✔ | ✔ | rosto, tom da pele e as peças ligadas a eles, como olhos, sobrancelhas, cílios, mãos e pés |
| **Corpo** | ✔ | ✔ | os controles de músculo, peso e formato de cada região |
| **Estilo e cor do cabelo** | ✔ | ✔ | dois itens separados |
| **Estilo e cor da barba** | | ✔ | dois itens separados |
| **Maquiagem** | ✔ | | todas as peças |
| **Unhas** | ✔ | | o estilo escolhido |
| **Tatuagens** | ✔ | ✔ | todas as que estão no corpo |
| **Brincos e piercings** | ✔ | ✔ | todas as peças |
| **Traje de banho** | ✔ | ✔ | as peças guardadas como traje de banho |
| **Traje salvo** | ✔ | | o traje salvo do guarda-roupa |
| **Força** | ✔ | ✔ | nível (Lucia até 5, Jason até 4) |
| **Fôlego** | ✔ | ✔ | nível (1 a 4) e barra (até 100) |
| **Foco** | ✔ | ✔ | nível (1 a 4) e barra (até 100) |
| **Saúde** | ✔ | ✔ | barra (até 100) |
| **Resistência na luta** | ✔ | ✔ | barra (até 100) |
| **Peso** | ✔ | ✔ | nível (1 a 4) |

## Requisitos

| | O que é | Para quê |
|---|---|---|
| **PS5 desbloqueado** | console que já roda payloads `.elf` | rodar o JayLu |
| **[Garlic SaveMgr](https://github.com/earthonion/garlic-savemgr)** | payload de earthonion, **obrigatório** | abrir e fechar o save. Precisa estar aberto enquanto você usa o JayLu |
| **GTA VI** | com pelo menos um save manual | o JayLu não cria saves |
| **Celular, tablet ou PC** | com navegador, na mesma rede do PS5 | abrir o painel |
| [Payload Manager](https://github.com/itsPLK/ps5-payload-manager) | opcional, recomendado | instalar e abrir os dois payloads sem PC |

## Compatibilidade

| | Situação |
|---|---|
| `PPSA01547` 01.003.001, firmware 14.42 | ✅ Guardar e restaurar funcionaram com a versão 3.1 |
| `PPSA01547`, outras versões do jogo | ❔ Não testado |
| `PPSA38500` e `PPSA29660` | ❔ Reconhecidas pelo payload, não testadas |
| Outros firmwares | ❔ Não testado |
| Garlic SaveMgr | ✅ 2.0.8. Outras versões não foram testadas |

> [!NOTE]
> A versão **3.2** (a primeira pública) foi testada só no computador, com cópias de saves reais e um Garlic simulado. A forma de gravar é a mesma da 3.1, que rodou no console da tabela. Testou em outra combinação? Conte numa [issue](../../issues), dizendo a edição e a versão do jogo, o firmware e a versão do Garlic.

## Instalação

### 1. Garlic SaveMgr

1. No Payload Manager, abra **Gerenciar Payloads** e instale o **garlic-savemgr** pelo repositório oficial. Se preferir, baixe em [earthonion/garlic-savemgr](https://github.com/earthonion/garlic-savemgr/releases).
2. Inicie o Garlic.
3. Confira abrindo `http://IP-DO-PS5:8082` no navegador. Se aparecer a tela dele, está pronto.

### 2. JayLu

1. Baixe o `jaylu-attributes-restore_v3.2.elf` em [Releases](../../releases/latest).
2. Envie para o console:
   - **Payload Manager:** abra `http://IP-DO-PS5:8084` no navegador, entre em **Gerenciar Payloads**, toque no botão de enviar e escolha o arquivo. Ele fica instalado no painel.
   - **Sem o Payload Manager:** envie o `.elf` para o carregador de ELF do seu desbloqueio, como faz com os outros payloads.
3. Inicie o JayLu. Uma notificação na TV mostra o endereço do painel.

**Para atualizar**, feche o painel antigo, envie a versão nova e aceite substituir. O padrão, os backups e as fotos continuam.

## Como usar

### Antes de cada uso

1. Salve e **feche o GTA VI**.
2. Abra o **Garlic SaveMgr** e depois o **JayLu**.
3. No navegador, abra `http://IP-DO-PS5:8095`.
4. Espere aparecer **"Jogo fechado. Pronto para usar."**

### Primeira vez: guardar o seu padrão

O JayLu começa vazio. Nada é restaurado antes de você guardar.

1. Toque em **Trocar** e escolha o slot em que os personagens estão do jeito que você gosta.
2. Com a **Lucia** selecionada, toque em **Marcar os sem padrão**. Se preferir, marque só os itens que quer.
3. Toque no **Jason** e repita. O que você marcou na Lucia continua marcado.
4. Toque em **Guardar** e confirme. O save não muda nesta etapa.

### Quando algo mudar: restaurar

1. Escolha o slot que quer arrumar.
2. Toque em **Marcar o que mudou**, na Lucia e no Jason, ou marque item por item.
3. Toque em **Restaurar**, confira a lista e confirme. Pode levar até um minuto. Não abra o jogo enquanto isso.
4. Quando aparecer **"Restaurado e conferido"**, abra o jogo e **carregue aquele slot**.

> [!TIP]
> Carregue o slot pelo menu do jogo. O **Continuar** abre o autosave, que o JayLu não altera, e os personagens podem aparecer como estavam antes.

## As telas

| Onde | O que mostra ou faz |
|---|---|
| **Topo** | slot escolhido, nome da missão, porcentagem, data, hora e usuário. **Trocar** abre a lista de saves |
| **Lucia e Jason** | rosto em uso e quantos itens mudaram. Toque para escolher de quem são os itens da lista |
| **Coração** | relacionamento do save |
| **Rosto com chifres** | perfil criminal de cada um. Um `*` indica que o valor está na divisa entre dois níveis |
| **Só o que mudou** | esconde o que está igual ao padrão |
| **Marcar o que mudou** | marca tudo o que está diferente. Vira **Marcar os sem padrão** quando não há diferença e ainda falta guardar algo |
| **Item da lista** | toque no nome para abrir a comparação. **Igual**, **Mudou** ou **Sem padrão** mostra a situação |
| **Voltar ao padrão anterior** | troca o padrão atual pelo que estava guardado antes. Não mexe no save |
| **Fotos e fundo** | põe ou tira as suas imagens |
| **Fechar o painel** | encerra o payload |

## Como ele protege o save

1. **Só o usuário ativo.** Os saves dos outros usuários do console não são lidos nem alterados.
2. **Só o slot escolhido.** Nenhum outro save é gravado.
3. **Nada com o jogo aberto.** Se houver um jogo rodando, ou se não der para saber, ele para.
4. **Backup primeiro.** Uma cópia do slot é guardada e conferida antes de gravar. Sem backup, ele não grava.
5. **Só as partes certas.** O arquivo novo é aberto de novo, e ele confere que nenhuma parte do save fora dos itens dele mudou.
6. **Conferência no console.** Depois de gravar, ele fecha o save, abre outra vez e compara.
7. **Volta atrás.** Se a gravação falhar, ele devolve o original. Se nem isso der certo, avisa para você não abrir o jogo e mostra onde está o backup.

> [!CAUTION]
> O painel não tem senha. Qualquer aparelho da sua rede consegue abrir enquanto ele estiver ligado. Use numa rede de confiança e toque em **Fechar o painel** quando terminar.

## Limites conhecidos

- **Autosave:** não é lido nem alterado.
- **Força no máximo:** o jogo só aceita com o peso no nível 1. Restaurar a força máxima ajusta o peso junto, e o painel avisa.
- **Tatuagens:** as que o personagem comprou no jogo e não estão no padrão são mantidas.
- **Relacionamento:** em alguns pontos da história, o jogo limita ou trava o valor. Nesse caso ele não é alterado, e o painel avisa.
- **Traje salvo:** se houver outro traje no mesmo espaço, ele fica como está.
- **Tom da pele:** com rosto de outro personagem, pode não aparecer na primeira vez. Carregue o mesmo save duas vezes.
- **Corpo original do Jason:** se ele nunca foi alterado, não há o que guardar nesse item.
- **Altura:** não dá para mudar. O jogo não grava a altura no save.
- **Idioma:** o painel está só em português.

## Solução de problemas

| Mensagem ou sintoma | O que fazer |
|---|---|
| **"Abra o Garlic SaveMgr no Payload Manager."** | O Garlic não está rodando. Inicie ele e espere o painel atualizar sozinho |
| **"Já há um save aberto no Garlic."** | Abra `http://IP-DO-PS5:8082`, desmonte o save que está aberto e tente de novo |
| **"Há um jogo aberto."** | Feche o jogo pelo menu do PS5. Não basta voltar à tela inicial |
| **"O Garlic ficou ocupado por mais de 3 minutos."** | Ele deve estar fazendo um backup automático. Espere terminar |
| **"Não achei saves do GTA VI de..."** | Confira se o usuário certo está ativo no PS5 e se ele tem um save manual |
| **"O jogo salvou de novo depois que esta tela leu o slot."** | Normal se você jogou com o painel aberto. Confira a comparação, já atualizada, e repita |
| **"O usuário ativo do PS5 mudou..."** | Alguém trocou de usuário no console. A tela atualiza e mostra os saves da pessoa certa |
| **"Não consegui entender este save."** | O formato pode ter mudado numa atualização do jogo. O save não foi alterado. Abra uma [issue](../../issues) |
| **"O painel já está aberto"** (na TV) | O JayLu já está rodando. Abra o endereço mostrado na notificação |
| **A página não abre** | Confira o IP, se o aparelho está na mesma rede e se é `http://`, não `https://` |
| **O personagem não mudou no jogo** | Você entrou pelo Continuar? Carregue o slot. Se foi só a pele, carregue duas vezes |

### Voltar um backup manualmente

1. Pegue o arquivo em `/data/visual-gta/usuarios/ID/backups/` (por FTP ou pelo gerenciador de arquivos do seu console). O nome é parecido com `SARC0003_2026-12-31_19h22m01`.
2. Renomeie a cópia, deixando só a primeira parte: `SARC0003`.
3. Com o jogo fechado, monte o slot de mesmo número no Garlic e substitua o arquivo `SARC0003` pelo seu.
4. Desmonte o save.

## Perguntas frequentes

**Preciso mesmo do Garlic?**
Sim. O save do PS5 é criptografado, e é o Garlic que abre. O JayLu só trabalha com o save já aberto por ele.

**Preciso deixar o JayLu aberto enquanto jogo?**
Não. Ele só serve com o jogo fechado.

**Ele muda missões, dinheiro ou troféus?**
Não. Ele só altera os itens da [tabela](#tudo-o-que-ele-guarda-e-restaura) que você marcar.

**Posso guardar de um slot e restaurar em outro?**
Sim. O padrão é do usuário e vale para todos os slots dele.

**Dá para deixar a Lucia com o rosto da Mandy?**
O JayLu guarda e restaura o rosto que já está no seu save. Para trocar de rosto pela primeira vez, use um editor como o [Save Garage](https://github.com/NotHGM/save-garage).

**Funciona no Xbox ou no PC?**
Não. É um payload de PS5.

**Funciona num PS5 sem desbloqueio?**
Não. Nesse caso, veja o [Save Garage](https://github.com/NotHGM/save-garage).

## Níveis e pontuações

A Rockstar não divulga estes números. Eles vêm de análises e medições da comunidade (veja os [créditos](#créditos)) e servem para o painel mostrar o nome certo do nível.

| Perfil criminal | Pontuação |
|---|---|
| 🟡 Profissional | 10 a -10 |
| 🟠 Hostil | -11 a -40 |
| 🟣 Brutal | -41 a -70 |
| ⚪ Psicopata | -71 a -100 |
| 💢 Ponto de ruptura | contador em 1 ou 2, de 3 |
| ⚫ Irremediável | contador em 3, definitivo no jogo |

| Relacionamento | Pontos |
|---|---|
| 4 de 4, Pegando fogo | 86 a 100 |
| 3 de 4, Apaixonados | 61 a 85 |
| 2 de 4, Parceiros no crime | 21 a 60 |
| 1 de 4, Sem gás | 0 a 20 |

## Arquivos no console

Tudo fica em `/data/visual-gta/`:

| Caminho | O que é |
|---|---|
| `usuarios/ID/perfil.json` | o seu padrão |
| `usuarios/ID/perfil-anterior.json` | o padrão de antes, usado pelo botão de voltar |
| `usuarios/ID/backups/` | cópias dos slots e dos padrões antigos. Não são apagadas sozinhas |
| `fotos/` | as imagens que você pôs no painel |
| `registro.txt` | histórico do que o payload fez, útil para abrir uma issue |

**Para desinstalar**, feche o painel, remova o payload e apague a pasta `/data/visual-gta/`. Copie antes os backups que quiser manter.

## Compilar

Precisa do [ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk), de `make` e de Python 3.

```sh
git clone https://github.com/gabriel-bogo/jaylu-attributes-restore
cd jaylu-attributes-restore
export PS5_PAYLOAD_SDK=/opt/ps5-payload-sdk
make          # gera jaylu-attributes-restore_v3.2.elf
make teste    # ferramenta de linha de comando para testar o núcleo no computador
```

| Pasta | O que tem |
|---|---|
| `src/main.c` | servidor do painel, conversa com o Garlic, backups e conferências |
| `src/nucleo.c` | lê o formato do save, compara, guarda e restaura |
| `src/pagina.modelo.html` | a página do painel |
| `dados/` | nomes das peças e dos rostos, e o padrão inicial vazio |
| `ferramentas/` | junta a página com os nomes |
| `testes/` | usa o núcleo com uma cópia de um save, no computador |

Os ícones e o fundo são desenhos próprios. Para usar os seus ícones, crie a pasta `icones-pessoais/` com `crime0.png` a `crime5.png` e `rel0.png` a `rel3.png` e compile.

Ideias e correções são bem-vindas em [issues](../../issues) e pull requests. **Nunca anexe o seu save numa issue pública.**

## Créditos

- **[Save Garage](https://github.com/NotHGM/save-garage)**, de NotHGM (GPL v3): regras de níveis e barras, tabelas de peças, camadas do corpo, tons de pele e nomes. Se este projeto ajudou você, [apoie o original](https://savegarage.dev/support).
- **[Garlic SaveMgr](https://github.com/earthonion/garlic-savemgr)**, de earthonion: abre os saves no console. Sem ele, o JayLu não existiria.
- **[GTA-6-Save-decrypt](https://github.com/alfizari/GTA-6-Save-decrypt)**, de alfizari: formato do arquivo de save.
- **[ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk)**, de John Törnblom e colaboradores: ferramentas para compilar.
- **[Payload Manager](https://github.com/itsPLK/ps5-payload-manager)**, de itsPLK: instalação e uso sem PC.
- Faixas do perfil criminal: [v3ry3d](https://www.v3ry3d.com/en-profil-criminel-gta-6.html) e [gta6-honor-editor](https://github.com/noburuboer/gta6-honor-editor), de noburuboer.
- Faixas do relacionamento: [gta6-relationship-editor](https://github.com/noburuboer/gta6-relationship-editor), de noburuboer.
- **[LZ4](https://github.com/lz4/lz4)**, de Yann Collet (BSD de 2 cláusulas, em [LICENSE-LZ4](LICENSE-LZ4)).

## Licença

Based on Save Garage by NotHGM (https://github.com/NotHGM/save-garage)

**Esta é uma versão modificada, que usa partes do Save Garage. Não é o Save Garage oficial**, e o NotHGM não fez, não verificou e não dá suporte a ela.

Distribuído sob a [GNU GPL v3](LICENSE), com os termos adicionais do Save Garage em [NOTICE](NOTICE). Quem distribuir uma versão deste projeto precisa manter os dois. Sem garantia de nenhum tipo.

Projeto de fã, sem ligação com a Rockstar Games, a Take-Two Interactive ou a Sony. Grand Theft Auto é marca da Take-Two Interactive. Nenhum arquivo do jogo está incluído.
