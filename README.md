# JayLu Attributes Restore

*English version: [README.en.md](README.en.md)*

Payload para PS5 desbloqueado que **guarda e restaura o visual e os atributos da Lucia e do Jason** nos saves do modo história do GTA VI. Você deixa os personagens do seu jeito, guarda como padrão e, quando o jogo mudar alguma coisa, restaura só o que quiser pelo navegador do celular ou do computador.

JayLu = Jason + Lucia.

Based on Save Garage by NotHGM (https://github.com/NotHGM/save-garage)

**Esta é uma versão modificada, que usa partes do Save Garage. Não é o Save Garage oficial**, e o NotHGM não fez, não verificou e não dá suporte a ela.

<p>
<img src="docs/painel.png" width="260" alt="Tela principal: slot escolhido, Lucia, Jason, relacionamento e perfil criminal">
<img src="docs/confirmar.png" width="260" alt="Confirmação com a lista do que será restaurado">
<img src="docs/detalhe.png" width="260" alt="Comparação entre o save e o padrão, item por item">
</p>

## O que ele guarda e restaura

| | Itens |
|---|---|
| **Os dois** | relacionamento |
| **Visual** | rosto e pele, corpo, cabelo e cor, barba e cor (Jason), maquiagem e unhas (Lucia), tatuagens, brincos e piercings |
| **Roupas guardadas** | traje de banho, traje salvo (Lucia) |
| **Habilidades** | força, fôlego, foco, saúde, resistência na luta, peso |
| **Perfil criminal** | pontuação e ponto de ruptura de cada um |

Cada item é marcado separadamente, por personagem. Dá para restaurar só as tatuagens do Jason, por exemplo.

## Antes de usar

- **Faça uma cópia dos seus saves fora do console.** O payload faz backup sozinho antes de gravar, mas mexer em save sempre tem risco. Use por sua conta.
- Só para o modo história. Não use com uma conta conectada à PSN.
- Você precisa de um PS5 desbloqueado que rode payloads `.elf` e do [Garlic SaveMgr](https://github.com/earthonion/garlic-savemgr) aberto (porta 8082). É ele que abre e fecha o save.

### O que foi testado

| | |
|---|---|
| Console | PS5, firmware 14.42 |
| Jogo | `PPSA01547`, versão 01.003.001 |
| Garlic SaveMgr | 2.0.8 |
| Versão 3.1 | usada no console acima: guardar e restaurar funcionaram |
| **Versão 3.2 (esta)** | **testada só no computador**, com cópias de saves reais e um Garlic simulado |

As edições `PPSA38500` e `PPSA29660` são reconhecidas, mas **ninguém testou ainda**. Se você testar, conte numa issue.

## Como usar

1. Baixe o `.elf` em [Releases](../../releases) e envie para o PS5 (pelo Payload Manager, por exemplo).
2. Entre com o seu usuário no PS5, **feche o jogo** e abra o Garlic SaveMgr.
3. Inicie o JayLu. Uma notificação na TV mostra o endereço. Abra no navegador de um aparelho na mesma rede: `http://IP-DO-PS5:8095`.
4. Na primeira vez não há padrão nenhum. Escolha o slot, toque em **Marcar os sem padrão** (ou marque item por item) e em **Guardar**. Repita para o outro personagem.
5. Quando algo mudar no jogo, escolha o slot, toque em **Marcar o que mudou** e em **Restaurar**.
6. Abra o jogo e **carregue o slot**. O "Continuar" abre o autosave, que o JayLu não altera.

Se o tom da pele não aparecer, carregue o mesmo save duas vezes.

## Como ele protege o save

- Só enxerga os saves do usuário que está ativo no PS5 e só grava no slot que você escolheu.
- Não faz nada com o jogo aberto.
- Antes de gravar, guarda uma cópia do slot em `/data/visual-gta/usuarios/ID/backups/`.
- Depois de gravar, lê de novo e confere. Se algo não bater, devolve o save original e avisa.
- Confere que só mudaram os blocos do save que ele pode mexer.

O painel não tem senha: qualquer aparelho da sua rede consegue abrir. Feche pelo botão **Fechar o painel** quando terminar.

## Faixas de pontuação

A Rockstar não divulga estes números. Eles vêm da comunidade (veja os créditos).

| Perfil criminal | Pontuação | | Relacionamento | Pontos |
|---|---|---|---|---|
| Profissional | 10 a -10 | | Sem gás | 0 a 20 |
| Hostil | -11 a -40 | | Parceiros no crime | 21 a 60 |
| Brutal | -41 a -70 | | Apaixonados | 61 a 85 |
| Psicopata | -71 a -100 | | Pegando fogo | 86 a 100 |

Ponto de ruptura e Irremediável dependem de um contador separado, de 0 a 3.

## Compilar

Precisa do [ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk) e de Python 3.

```sh
export PS5_PAYLOAD_SDK=/opt/ps5-payload-sdk
make          # gera jaylu-attributes-restore_v3.2.elf
make teste    # ferramenta de linha de comando para testar o núcleo no computador
```

| Pasta | O que tem |
|---|---|
| `src/` | o payload em C (`main.c` cuida do painel e do Garlic, `nucleo.c` lê e altera o save) e a página (`pagina.modelo.html`) |
| `dados/` | nomes das peças e dos rostos, e o padrão inicial vazio |
| `ferramentas/` | junta a página com os nomes |
| `testes/` | ferramenta para usar o núcleo com uma cópia de um save |

Os ícones e o fundo são desenhos próprios. Para usar os seus ícones, crie `icones-pessoais/` com `crime0.png` a `crime5.png` e `rel0.png` a `rel3.png`, e compile. Fotos dos personagens e do fundo podem ser postas pela própria tela e ficam só no console.

## Créditos

- **[Save Garage](https://github.com/NotHGM/save-garage)**, de NotHGM (GPL v3): regras de níveis e barras, tabelas de peças, camadas do corpo, tons de pele e nomes. Se este projeto ajudou, [apoie o original](https://savegarage.dev/support).
- **[GTA-6-Save-decrypt](https://github.com/alfizari/GTA-6-Save-decrypt)**, de alfizari: formato do arquivo de save.
- **Garlic SaveMgr**, de earthonion: abre os saves no console.
- Faixas do perfil criminal: [v3ry3d](https://www.v3ry3d.com/en-profil-criminel-gta-6.html) e [gta6-honor-editor](https://github.com/noburuboer/gta6-honor-editor). Faixas do relacionamento: [gta6-relationship-editor](https://github.com/noburuboer/gta6-relationship-editor).
- **[LZ4](https://github.com/lz4/lz4)**, de Yann Collet (BSD de 2 cláusulas, em `LICENSE-LZ4`).

## Licença

[GNU GPL v3](LICENSE), com os termos adicionais do Save Garage em [NOTICE](NOTICE). Quem distribuir uma versão deste projeto precisa manter os dois.

Projeto de fã, sem ligação com a Rockstar Games, a Take-Two Interactive ou a Sony. Grand Theft Auto é marca da Take-Two Interactive. Nenhum arquivo do jogo está incluído.
