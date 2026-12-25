# Sino Mudo — bíblia de identidade visual original

**Versão:** 0.1  
**Status:** direção visual aprovada para prototipagem; arte final ainda não produzida.  
**Meta técnica:** identidade legível em terceira pessoa e viável no alvo mínimo de hardware do projeto.

## 1. Princípio de identidade

**Gótico acústico:** o castelo não é apenas medieval e sombrio. Sua arquitetura foi construída para conduzir, armazenar e interromper vibrações. O silêncio é representado por superfícies absorventes, espaços vazios e linhas interrompidas; a ressonância, por anéis concêntricos, sulcos e respostas luminosas discretas.

A identidade deve evitar a imitação de franquias conhecidas. Não usar silhuetas, roupas, armas, brasões, interfaces, mapas ou sequências visuais reconhecíveis de outros jogos.

## 2. Paleta de cor

| Token | HEX | Uso |
|---|---|---|
| Basalto | #20272A | superfícies escuras, molduras, interface |
| Ardósia fria | #40545A | pedra secundária, tecido e planos médios |
| Verde de cobre | #315B56 | mecanismos inativos e detalhes minerais |
| Latão oxidado | #B38A4A | ferragens, instrumentos, foco de interação |
| Marfim antigo | #D9CFB7 | texto, inscrições e leitura de alto contraste |
| Brasa apagada | #B96C52 | alerta, risco e estado instável |
| Eco ativo | #79C7B2 | resposta temporária do Pulso de Eco |

Regras:
- A maior parte da imagem deve permanecer em basalto, ardósia e pedra neutra.
- Latão é material funcional, não ornamento espalhado.
- Eco ativo aparece apenas em objetos que respondem à ressonância.
- Não depender apenas de cor: cada estado também altera forma, emissividade e som.
- Evitar bloom forte e flashes; a leitura deve funcionar em brilho baixo.

## 3. Linguagem de formas

- **Arquitetura:** arcos altos, contrafortes, anéis incompletos e canais esculpidos na pedra.
- **Mecanismos:** três anéis desalinhados que se alinham quando ativados.
- **Sinalização:** marcas em pares e grupos de três, com uma interrupção indicando ausência de resposta.
- **Interface:** círculos incompletos, linhas radiais e pequenas marcas de escala inspiradas em instrumentos de afinação.
- **Silhueta do jogador:** forma vertical e assimétrica, com gola/manto curto de um lado e ferramenta de ressonância claramente visível.

## 4. Materiais e superfície

| Material | Base visual | Resposta |
|---|---|---|
| Pedra absorvente | basalto fosco, poros finos | quase nenhuma reflexão |
| Pedra condutora | ardósia com sulcos radiais | resposta suave ao Eco |
| Cobre antigo | verde oxidado com bordas gastas | highlights localizados |
| Latão de instrumento | dourado escurecido, riscos de uso | foco de interação |
| Tecido de viagem | trama grossa, pouca reflexão | movimento contido |
| Vidro acústico | translúcido leitoso | refração mínima, sem brilho excessivo |

Não usar texturas 4K por padrão. A primeira ala deve funcionar com materiais simples, tiling e mapas pequenos. Nanite e Lumen não são requisitos.

## 5. Personagem principal — codinome de produção: O Afinador

O nome civil permanece aberto. O epíteto descreve a função narrativa e não deve virar um título genérico repetido em diálogos.

### Silhueta
- Adulto viajante, proporção humana funcional.
- Casaco de viagem assimétrico até metade da coxa, com uma aba curta de proteção no ombro esquerdo.
- Gola alta dobrada, sem capuz permanente cobrindo o rosto.
- Cinto de ferramentas e bolsa pequena de registros.
- Braçadeira/instrumento de latão no antebraço esquerdo, com três anéis concêntricos móveis.
- Botas e luvas práticas; sem armadura pesada que sugira um guerreiro de elite.

### Leitura de materiais
- Tecido principal em ardósia fria.
- Camada interna em marfim antigo sujo.
- Ferragens de latão oxidado.
- Pequenos detalhes verde-cobre junto ao instrumento.
- Brasa apagada reservada para perigo ou falha do mecanismo.

### Regra de originalidade
Não usar chicote, espada icônica, capa longa, cabelo ou roupa associados a protagonista reconhecível de outra franquia. O instrumento de ressonância é ferramenta de exploração, não arma disfarçada.

### Equipamento de ressonância
Um afinador mecânico preso ao antebraço esquerdo. Três aros de latão giram em eixos diferentes; ao emitir o Pulso de Eco, os aros alinham por um instante e liberam um anel de leitura no ambiente. Deve ser reconhecível em close e em silhueta.

## 6. Feedback do Pulso de Eco

1. Preparação: os três aros vibram fora de fase; som seco de metal.
2. Emissão: uma onda curta e translúcida se expande junto ao chão e superfícies próximas.
3. Resposta: inscrições preparadas acendem em eco ativo, do centro para fora.
4. Dissipação: a onda desaparece sem explosão, partículas excessivas ou distorção permanente.

Duração visual-alvo: 0,8 a 1,2 s para emissão e leitura inicial; objetos revelados podem permanecer visíveis por uma janela definida pelo design do mecanismo. Sem strobe e sem flashes brancos.

## 7. UI e ícones

- Fonte de interface: sans-serif legível, com numerais tabulares.
- Títulos: serifada discreta apenas em nomes de regiões e capítulos.
- Ícone de interação: círculo incompleto com uma marca radial.
- Ícone de capacidade: três aros concêntricos.
- Checkpoint: coluna baixa com três sulcos horizontais e núcleo de latão.
- Estado salvo: dois anéis alinhados; falha: anéis desalinhados com marca de atenção.
- Prompts devem usar verbo curto + objeto: “Registrar progresso”, “Ativar mecanismo”.

## 8. Regras de produção e desempenho

- Silhueta deve ser legível a 10–15 m.
- Materiais sem dependência de translucência cara, salvo o pulso.
- Limitar partículas a poucos elementos grandes e legíveis.
- Preferir luzes estáticas/baked na primeira ala.
- Não exigir simulação de tecido; animação secundária pode ser simples oscilação de uma aba.
- Modelos de cenário modulares e pivôs consistentes.
- O primeiro pacote visual deve conter um personagem, um mecanismo, um checkpoint e três materiais arquitetônicos; não produzir dezenas de props antes de validar a leitura.

## 9. Entregáveis de arte

| Asset | Entrega | Estado |
|---|---|---|
| SM_Player_Afinador | malha final com UV e LODs | brief pronto; modelagem pendente |
| SK_Player_Afinador | esqueleto compatível com retarget UE5 | especificação pendente de rig |
| MI_Player_Cloth / MI_Player_Brass | materiais mestres/instâncias | tokens definidos; assets pendentes |
| FX_EchoPulse | onda curta e leitura de inscrições | comportamento especificado; Niagara pendente |
| SM_Checkpoint_TuningChamber | coluna de afinação | ator proxy C++ existe; arte final pendente |
| UI_InteractionPrompt | prompt contextual | especificação pronta; widget pendente |
| UI_Ability_EchoPulse | ícone da capacidade | linguagem definida; arte pendente |

## 10. Critério de aprovação visual

A identidade só é considerada estabelecida quando o personagem, o checkpoint e um mecanismo podem ser reconhecidos sem depender de texto; quando o Eco é distinguível de luz de dano; e quando a paleta continua legível em escala reduzida e em brilho baixo.
