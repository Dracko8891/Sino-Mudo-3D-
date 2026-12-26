# Estudo de referência estrutural — Castlevania: Symphony of the Night

**Finalidade:** extrair princípios de exploração, progressão e leitura espacial para o design original de Sino Mudo.  
**Limite:** análise crítica, não reprodução de detonado. Não copiar mapas, salas, personagens, nomes próprios, diálogos, sequência narrativa, arte, interface, música ou conteúdo audiovisual.

## 1. Fontes consultadas

- RPGClassics, walkthrough de Symphony of the Night: descreve progressão aberta, dependências de capacidades, revisitas, atalhos e uma segunda configuração do castelo. É um guia comunitário, não documentação oficial. https://shrines.rpgclassics.com/psx/castlevsn/walkthrough.shtml
- Gamer Corner Guides: reúne walkthrough, mapas, áreas, itens e capacidades, e informa que a cobertura principal se baseia na versão original de PlayStation, com diferenças pontuais em outras edições. https://ffxiv.gamercorner.net/sotn/

Os guias ajudam a reconstruir a lógica geral, mas não substituem captura e verificação direta no jogo. Diferenças entre versões devem ser registradas antes de transformar observações em requisitos.

## 2. Estrutura de progressão observada

### 2.1 Castelo conectado, não fases isoladas

A exploração ocorre em uma rede de áreas com ligações físicas e pontos de referência. O jogador atravessa regiões, encontra bloqueios, obtém novas capacidades e retorna a locais anteriores por rotas que agora fazem sentido.

**Aplicação em Sino Mudo:** manter um grafo arquitetônico como fonte de verdade. Cada conexão declara origem, destino, elevação, tipo de passagem, sentido permitido, condição de acesso e estado de validação. O mapa do jogador será uma projeção descoberta desse grafo.

### 2.2 Bloqueios por capacidade e por estado do mundo

A progressão não depende apenas de chaves. Existem bloqueios que pedem capacidade de travessia, item específico, condição de evento ou compreensão de mecanismo.

**Aplicação em Sino Mudo:** classificar bloqueios por função:
- KEY_ITEM: exige objeto de história.
- TRAVERSAL_ABILITY: exige capacidade de movimento.
- WORLD_STATE: exige alteração de estado de uma máquina ou região.
- PUZZLE_STATE: exige resolver mecanismo local.
- ONE_WAY_DROP: conexão física de mão única.
- OPTIONAL_SECRET: recompensa opcional, nunca bloqueio obrigatório sem pista suficiente.

A validação futura deve provar que existe rota inicial até cada objetivo obrigatório e que a nova capacidade abre uma rota antes inacessível.

### 2.3 Retorno com propósito

O retorno é valioso quando o jogador percebe uma mudança concreta: acesso novo, atalho, informação contextual ou recompensa. Retorno sem alteração perceptível vira deslocamento vazio.

**Aplicação em Sino Mudo:** cada revisita obrigatória registra:
1. O que o jogador já viu.
2. O que mudou desde a última visita.
3. Qual pista permite reconhecer a mudança.
4. Qual benefício compensa o retorno.
5. Qual rota reduz deslocamento repetido.

### 2.4 Marcos e serviços de navegação

A referência descreve pontos de salvamento, transporte entre pontos e serviço de compra. A função de design é reduzir o custo de navegação e permitir reorganização da exploração.

**Aplicação em Sino Mudo:** introduzir pontos de registro e transporte somente quando o tamanho do mapa justificar. No primeiro recorte, usar um ponto de registro legível e um atalho físico que feche um circuito. Não implementar uma rede de teleporte antes de existir distância suficiente para justificá-la.

### 2.5 Conteúdo obrigatório versus exploração opcional

O walkthrough aponta que algumas rotas permitem alcançar um encerramento antes de explorar a maior parte do conteúdo. Isso demonstra a separação entre avanço mínimo e completude.

**Aplicação em Sino Mudo:** definir três estados:
- critical_path: necessário para concluir o arco principal.
- optional_path: exploração e recompensa sem bloquear o arco.
- completion_path: conteúdo para exploração extensa e domínio do mundo.

Porcentagem de mapa explorado não deve ser confundida com progresso narrativo.

### 2.6 Mudança de configuração do castelo

A referência utiliza uma segunda configuração ampla do castelo para alterar relações espaciais e distribuir novos desafios. A lição não é duplicar um mapa espelhado; é que uma mudança de estado global pode dar novo significado a espaços conhecidos.

**Aplicação em Sino Mudo:** reservar reconfiguração arquitetônica para fase posterior. A versão futura deverá ser uma transformação sistêmica com justificativa narrativa e regras próprias, não apenas inverter coordenadas ou repetir salas.

## 3. Padrões que devem ser medidos

| Padrão | Pergunta de análise | Critério para Sino Mudo |
|---|---|---|
| Loop espacial | A rota retorna a lugar conhecido? | Economiza deslocamento e reforça orientação. |
| Atalho | O jogador abre conexão de mão dupla? | Legível dos dois lados e persistente. |
| Gate por capacidade | Uma habilidade muda o acesso? | O grafo antes/depois demonstra a diferença. |
| Marco visual | O jogador reconhece a região sem mapa? | Cada setor recebe silhueta, material e assinatura de luz. |
| Ponto de registro | O jogador entende onde o progresso é preservado? | Feedback visual e sonoro explícito. |
| Segredo | A descoberta é inferível por pistas? | Sem caça arbitrária obrigatória. |
| Retorno | A revisita oferece conteúdo novo? | Motivo, pista e recompensa documentados. |
| Verticalidade | Pisos se conectam fisicamente? | Escadas, passarelas, elevadores e aberturas têm geometria coerente. |

## 4. Tradução para a identidade original de Sino Mudo

O elemento central será a relação entre arquitetura, silêncio e ressonância. A mecânica de exploração não deve depender de imitar transformações ou capacidades específicas de outro jogo.

Vocabulário original proposto:
- **Ressonância:** fenômeno que permite perceber marcas acústicas e estados ocultos.
- **Câmara de Afinação:** ponto de registro e leitura de pistas.
- **Selo de Contraponto:** bloqueio arquitetônico que responde a uma sequência ambiental.
- **Pulso de Eco:** capacidade inicial de revelar temporariamente caminhos e inscrições.
- **Vigia Oco:** arquétipo de encontro que ensina leitura de sinais e posicionamento, sem copiar inimigos existentes.

Nomes e regras são propostas de pré-produção e podem ser refinados, mas devem permanecer originais.

## 5. Riscos de adaptação

- **Cópia estrutural excessiva:** sequência de áreas, bloqueios e recompensas muito semelhante pode produzir imitação reconhecível. Mitigação: topologia própria e justificativa narrativa ligada ao sino.
- **Backtracking artificial:** obrigar travessias longas sem alteração. Mitigação: atalhos, novos contextos e objetivos próximos.
- **Mapa enganoso:** mostrar conexões inexistentes. Mitigação: gerar mapa a partir do grafo validado.
- **Progressão quebrável:** contornar bloqueio obrigatório sem receber informação necessária. Mitigação: classificar gates e validar rotas críticas.
- **Escopo prematuro:** planejar o castelo inteiro antes de provar uma região. Mitigação: fechar primeiro a vertical slice de dois pisos.

## 6. Entregáveis derivados

1. VERTICAL_SLICE_CONTENT_PLAN.md: arco original para a ala inicial.
2. initial-wing.json: fonte espacial; receberá identificadores de portas, atalhos e gates quando a geometria for definida.
3. Modelo persistente: capacidades, mecanismos ativados, atalhos abertos, áreas descobertas e checkpoint.
4. Mapa de dependências: capacidades necessárias para cada rota crítica e opcional.

## 7. Veredito de design

A principal lição aproveitável é a combinação de **mundo conectado + capacidades que mudam acesso + revisitas com propósito + exploração além do caminho mínimo**. Sino Mudo deve diferenciar-se pela arquitetura acústica e por mecanismos que alteram a leitura do espaço. O recorte inicial precisa demonstrar um ciclo completo antes de expandir o castelo.
