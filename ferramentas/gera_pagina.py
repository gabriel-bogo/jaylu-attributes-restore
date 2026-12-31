#!/usr/bin/env python3
"""Junta src/pagina.modelo.html com os nomes das peças (dados/) e grava src/pagina.html.

Ícones: por padrão a página usa os desenhos próprios. Quem quiser usar os seus põe crime0.png a crime5.png e
rel0.png a rel3.png na pasta icones-pessoais/ (fora do git)."""
import base64, json, pathlib

raiz = pathlib.Path(__file__).resolve().parent.parent
ler = lambda c: (raiz / c).read_text(encoding='utf-8')


def icones(nome, quantos):
    arqs = [raiz / 'icones-pessoais' / f'{nome}{i}.png' for i in range(quantos)]
    return ['data:image/png;base64,' + base64.b64encode(a.read_bytes()).decode() if a.exists() else '' for a in arqs]


dados = ler('dados/nomes.js') + 'const NR=' + ler('dados/rostos.json') + ';const ICO=' + json.dumps({'crime': icones('crime', 6), 'rel': icones('rel', 4)}) + ';'
modelo = ler('src/pagina.modelo.html')
assert modelo.count('/*NOMES*/') == 1
(raiz / 'src/pagina.html').write_text(modelo.replace('/*NOMES*/', dados), encoding='utf-8')
