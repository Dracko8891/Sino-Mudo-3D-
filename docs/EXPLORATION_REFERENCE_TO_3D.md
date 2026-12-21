# Referência de exploração e adaptação para 3D

**Projeto:** Sino Mudo 3D  
**Status:** proposta técnica de adaptação; não representa gameplay implementado.  
**Referência analisada:** Castlevania: Symphony of the Night (estrutura de exploração e progressão).  
**Regra de propriedade intelectual:** usar princípios gerais de design de jogos, sem reproduzir mapas, textos de detonado, nomes de áreas, personagens, itens, diálogos, sequência de eventos ou identidade visual protegida.

## 1. Resultado da análise estrutural

A referência demonstra cinco princípios úteis:

1. **Mundo interligado:** áreas diferentes compartilham conexões e atalhos; não são fases independentes.
2. **Progressão por capacidade:** certas passagens só ficam acessíveis depois que o jogador aprende ou obtém uma capacidade apropriada.
3. **Retorno com propósito:** revisitar um local conhecido deve revelar uma nova rota, um segredo ou uma conexão útil.
4. **Descoberta espacial:** o mapa se completa pela exploração; pontos de salvamento e transporte reduzem deslocamentos repetitivos.
5. **Mudança de estado do mundo:** uma segunda configuração transforma a navegação e a interpretação do espaço, em vez de apenas acrescentar salas lineares.

A força desse modelo está no encadeamento entre espaço, descoberta e progressão. A adaptação 3D precisa manter esse encadeamento, mas resolver problemas que o plano 2D não possui: altura livre, visibilidade, colisão, orientação da câmera, distância real entre portas, navegação em escadas e leitura de rotas em vários pavimentos.

## 2. Tradução para o Sino Mudo 3D

### 2.1 O que muda

| Estrutura de exploração | Representação no jogo 3D |
|---|---|
| Sala desenhada no mapa | Volume navegável com limites, piso, teto e colisão |
| Conexão entre salas | Portal físico com posição, orientação e dimensões |
| Caminho bloqueado | Porta, grade, mecanismo ou obstáculo com condição de acesso |
| Capacidade adquirida | Habilidade de travessia com regra verificável |
| Atalho | Conexão persistente que reduz o percurso entre regiões |
| Segredo | Espaço oculto com pista visual, sonora ou ambiental |
| Mapa descoberto | Mapa 3D simplificado, com andares e conexões conhecidas |
| Sala de salvamento | Ponto seguro com persistência de progresso |
| Transporte | Nó de deslocamento desbloqueável, separado da navegação física |
| Castelo em estado alternativo | Estado de mundo que altera conexões, mecanismos e acessibilidade |

### 2.2 Dados obrigatórios de cada espaço

Cada área navegável deverá registrar:

- ID estável e nome original.
- Região e pavimento.
- Coordenadas e limites em unidades do mundo.
- Elevação do piso, altura livre e volume espacial.
- Portais de entrada e saída com largura, altura, orientação e posição.
- Conexões físicas e direção permitida.
- Condição de acesso: livre, chave, capacidade, evento ou estado do mundo.
- Estado de descoberta pelo jogador.
- Referências de navegação e colisão.
- Estado de validação: não medido, provisório ou validado em execução.

Nenhuma conexão lógica poderá existir sem uma passagem física correspondente. Uma linha no grafo não prova que o personagem consegue atravessar o local.

### 2.3 Progressão como grafo

A progressão será orientada por um grafo de áreas e condições:

- **Nós:** salas, pátios, torres, criptas e áreas de transição.
- **Arestas:** portas, escadas, elevadores, pontes, passagens ocultas e quedas controladas.
- **Condições:** chaves, capacidades de travessia, eventos narrativos e estados do mundo.
- **Retornos:** conexões reabertas que encurtam caminhos anteriores.
- **Descoberta:** estado independente da liberação física da passagem.

O sistema deve distinguir três perguntas: o espaço existe? O jogador já o descobriu? O jogador já pode atravessá-lo? Misturar essas condições produziria mapas incorretos e bloqueios de progressão difíceis de depurar.

## 3. Aplicação ao bloco arquitetônico já existente

O arquivo `world/initial-wing.json` contém nove espaços e nove conexões, distribuídos entre dois pavimentos. Ele será tratado como o primeiro setor físico do mundo, não como o castelo completo.

| Espaço atual | Função na exploração 3D |
|---|---|
| Vestíbulo de Entrada | orientação inicial e apresentação do marco arquitetônico |
| Grande Salão | hub visual e ponto de leitura das rotas |
| Capela Norte | ramificação de exploração e narrativa ambiental |
| Biblioteca Oeste | espaço de investigação e descoberta |
| Arsenal Leste | ala de serviço e acesso à circulação vertical |
| Galeria Oeste | rota elevada e conexão entre setores |
| Galeria Leste | rota elevada com abertura da escadaria |
| Passarela Norte | conexão transversal superior |
| Passarela Sul | segunda conexão transversal superior |

### Rota-base do primeiro setor

1. **Orientação:** entrada até o Grande Salão; o jogador identifica os principais marcos visuais.
2. **Exploração horizontal:** o hub permite reconhecer as três ramificações inferiores.
3. **Descoberta vertical:** a ala leste conduz à escadaria principal.
4. **Exploração superior:** as galerias e passarelas demonstram a relação espacial entre os dois pavimentos.
5. **Retorno:** o jogador regressa ao hub por uma rota conhecida, agora compreendendo melhor a geometria do setor.

Essa rota é uma sequência de validação arquitetônica e de navegação. Não é ainda uma campanha completa, nem comprova colisão, câmera ou movimentação de personagem.

## 4. Identidade original para a progressão ampliada

A expansão deverá usar regiões próprias, com nomes e silhuetas inéditos. Proposta inicial de macroestrutura:

1. **Limiar das Cinzas:** entrada, orientação e primeiro circuito seguro.
2. **Átrio do Sino:** hub central, conexões entre alas e referência visual de navegação.
3. **Arquivo das Vozes:** investigação, salas ocultas e pistas ambientais.
4. **Oficina do Silêncio:** mecanismos arquitetônicos e abertura de atalhos.
5. **Capela Submersa:** navegação vertical e leitura de espaços inundados, quando a mecânica estiver validada.
6. **Torre do Pêndulo:** travessia vertical, plataformas e rotas entre pavimentos.
7. **Cripta da Ressonância:** área profunda que conecta descobertas anteriores e encerra o primeiro grande arco de exploração.

Os nomes são propostas de trabalho, não conteúdo aprovado ou assets existentes.

### Estado alternativo: Ressonância Velada

Em vez de copiar um castelo invertido, o Sino Mudo poderá ter um estado alternativo original chamado **Ressonância Velada**. Esse estado não gira o cenário inteiro. Ele altera seletivamente:

- quais portas e passagens estão ativas;
- a posição de pontes e plataformas mecânicas;
- quais pistas sonoras e visuais podem ser percebidas;
- a relação entre áreas seladas e áreas acessíveis;
- alguns caminhos de retorno e atalhos.

A transição deverá ser previsível, reversível quando necessário e validada quanto a colisão, navegação, salvamento e prevenção de estados sem saída.

## 5. Interface de exploração em 3D

O jogador não deve depender exclusivamente de um minimapa plano.

A interface de navegação deverá combinar:

- mapa por pavimento, com alternância entre níveis;
- indicador de elevação e orientação;
- salas descobertas separadas de salas ainda desconhecidas;
- conexões confirmadas separadas de passagens suspeitas;
- marcos visuais nomeados pelo próprio mundo;
- indicação discreta de rotas bloqueadas, sem revelar automaticamente todos os segredos.

A câmera em terceira pessoa deve preservar a leitura dos marcos, evitar atravessar paredes e não esconder portas importantes em corredores estreitos.

## 6. Ferramentas e pipeline recomendados

### Visualização e validação inicial

**Three.js:** manter o visualizador atual como ferramenta leve de inspeção arquitetônica e de grafo. Ele serve para revisar escala, pavimentos, portais e relações espaciais; não deve ser tratado como prova de gameplay.

### Produção de assets

**Blender + glTF/GLB:** usar Blender para modelagem modular e exportação em glTF 2.0. O formato suporta malhas, materiais, texturas, câmeras, luzes e animações e é adequado à troca entre ferramentas e engines.

### Engine de produção

**Unreal Engine 5:** recomendação para a futura versão jogável, coerente com a direção já registrada na organização do projeto. Usar Navigation System/NavMesh para validar superfícies navegáveis e Level Streaming ou World Partition conforme o tamanho e a segmentação real do castelo. A versão exata e o projeto executável continuam pendentes de ambiente de desenvolvimento e teste; este documento não declara um projeto Unreal criado.

### Skills de processo disponíveis

O catálogo instalado contém skills gerais úteis para o fluxo: brainstorming, planejamento de implementação, execução de planos, desenvolvimento orientado a testes, depuração sistemática, revisão de código e verificação antes da conclusão. Não foi encontrado um pacote instalado específico de level design, Unreal ou Blender. A documentação oficial das ferramentas será a referência técnica, não uma skill fictícia.

## 7. Divisão de trabalho por especialidade

As funções abaixo são responsáveis organizacionais já definidas no projeto. Nesta sessão não há ferramenta de subagentes independentes; portanto, não se deve afirmar que trabalhadores autônomos foram despachados.

| Função | Entrega necessária |
|---|---|
| DES-01 — World & Level Design | grafo de progressão, rotas, gates, retornos e descoberta |
| ART-01 — Environment & Architecture | blockout modular, escala, portais, escadas e marcos |
| ENG-02 — World Systems & AI | dados de áreas, condições de acesso, estado do mundo e navegação |
| ENG-03 — Engine & Tools | pipeline Three.js/GLB/Unreal e validação de build |
| QA-01 — Functional & Progression | testes de rota, bloqueios, atalhos e prevenção de softlocks |
| PROD-03 — Documentation | rastreabilidade entre requisito, arquivo, teste e evidência |

## 8. Critérios de aceite para a adaptação

A primeira entrega de exploração 3D só poderá ser considerada validada quando:

- todas as áreas obrigatórias forem alcançáveis por rotas físicas reais;
- cada portal tiver dimensões e orientação definidas;
- escadas e transições verticais forem percorríveis nos dois sentidos previstos;
- o mapa por pavimento corresponder à geometria real;
- uma condição de acesso puder ser desbloqueada e persistir corretamente;
- um atalho puder ser aberto e reduzir o percurso;
- o retorno a uma área conhecida revelar uma nova possibilidade de exploração;
- o estado alternativo não gerar passagens impossíveis ou estados sem saída;
- salvamento e carregamento restaurarem o jogador em uma posição navegável;
- QA anexar evidências reproduzíveis.

## 9. Riscos e bloqueios conhecidos

- A auditoria arquitetônica existente encontrou conflito entre alturas livres declaradas e pavimentos superiores sobrepostos. Não se deve construir navegação final sobre essas cotas antes da resolução.
- Os portais atuais registram centros, mas ainda não têm dimensões completas.
- A escadaria tem coerência aritmética preliminar, mas ainda não tem validação de circulação, patamares, altura livre ou colisão.
- O protótipo Three.js atual é um visualizador de arquitetura, não um jogo executável.
- Não há projeto Unreal, personagem jogável ou validação de navegação em runtime confirmados.

## 10. Referências técnicas

- RPGFan, análise da estrutura de exploração e do castelo em duas configurações: https://www.rpgfan.com/review/castlevania-symphony-of-the-night-4/
- Visão geral das regras de exploração e progressão por capacidades: https://en.wikipedia.org/wiki/Castlevania:_Symphony_of_the_Night
- Blender Manual, exportação glTF 2.0: https://docs.blender.org/manual/en/latest/addons/scene_gltf2.html
- Unreal Engine 5.9, Navigation System: https://dev.epicgames.com/documentation/unreal-engine/basic-navigation-in-unreal-engine
- Unreal Engine 5.9, Level Streaming: https://dev.epicgames.com/documentation/en-us/unreal-engine/level-streaming-in-unreal-engine
- Unreal Engine 5.9, World Partition: https://dev.epicgames.com/documentation/en-us/unreal-engine/world-partition-in-unreal-engine

---

**Conclusão:** a referência serve como estudo de progressão interconectada. A implementação do Sino Mudo deve transformar essa lógica em um grafo espacial 3D original e testável. O primeiro marco é validar o setor inicial como espaço navegável; só depois ampliar o castelo e introduzir o estado alternativo.

## 11. Progressão original por capacidades e estados

O arquivo `world/exploration-progression.json` formaliza uma cadeia original de exploração com três capacidades:

1. **Escuta de Ressonância:** descoberta na Capela Norte; revela marcas e mecanismos sensíveis a vibrações.
2. **Sintonia Mecânica:** descoberta no Arquivo das Vozes; permite operar mecanismos de contrapeso.
3. **Passo Velado:** descoberta na Oficina do Silêncio; permite atravessar descontinuidades específicas no estado alternativo.

A cadeia abre o Arquivo, a Oficina, a Torre do Pêndulo e, por fim, a Cripta da Ressonância. O retorno ao hub é encurtado por atalhos liberados por eventos. A Ressonância Velada é ativada por um evento explícito na Torre, não automaticamente pela aquisição de uma habilidade.

O grafo separa regiões físicas já existentes de quatro regiões conceituais sem coordenadas aprovadas. Essas regiões futuras não são renderizadas como geometria e não devem receber medidas fictícias. O validador simula a cadeia de desbloqueios e rejeita regiões inalcançáveis, requisitos ausentes e transições de estado sem referência.

Esse modelo é uma proposta original de design e dados. As capacidades, gates, atalhos e eventos ainda não estão implementados como sistemas jogáveis.
