# Pesquisa técnica — ferramentas, pipeline e arquitetura

**Escopo:** ferramentas sem custo obrigatório para iniciar a vertical slice, compatibilidade com Unreal Engine 5.9 e cautela com licenças.  
**Perfil de hardware de referência:** Core i5-8400, 16 GB RAM e Intel UHD Graphics 630.  
**Regra:** ferramenta gratuita não significa asset livre; cada arquivo importado precisa de licença própria.

## 1. Decisão técnica para Unreal

### Gameplay Framework — adotar
Usar classes nativas para separar responsabilidades:
- GameMode: regras da sessão e classes padrão.
- Character/Pawn: corpo e movimento do jogador.
- PlayerController: entrada e intenção do jogador.
- ActorComponent: inventário, interação e estado reutilizável.
- GameInstance ou subsistema persistente: dados que sobrevivem à troca de mapa.
- SaveGame: estado que precisa sobreviver ao fechamento do jogo.

A documentação da Epic descreve a separação entre GameMode, GameInstance e os demais elementos do Gameplay Framework. Não concentrar inventário, save, portas e narrativa dentro do Character.  
Fonte: https://dev.epicgames.com/documentation/unreal-engine/gameplay-framework-in-unreal-engine?application_version=5.9

### Enhanced Input — adotar na próxima revisão de entrada
O projeto atual usa mapeamentos legados de teclado e mouse. Para expansão, migrar para Enhanced Input com Input Actions e Mapping Contexts. Isso facilita remapeamento, contextos de menu/jogo e ações como interagir, correr e ativar capacidade.

A migração deve ser feita em alteração isolada: habilitar o plugin, adicionar a dependência do módulo, criar assets de ação/contexto e só então remover os AxisMappings antigos. Não misturar a migração com mudança de câmera ou movimento.  
Fontes:
- https://dev.epicgames.com/documentation/en-us/unreal-engine/input-overview-in-unreal-engine
- https://dev.epicgames.com/documentation/unreal-engine/coder-03-configure-character-movement-with-cplusplus-in-unreal-engine?lang=en-US

### Interação — usar interface + componentes
Evitar referências rígidas do Character para cada tipo de porta, mecanismo, item ou ponto de registro. Definir contrato de interação com:
- possibilidade de interação;
- texto curto de contexto;
- execução da interação;
- identificador estável;
- resultado de estado.

Portas, mecanismos, objetos de leitura e pontos de registro podem implementar o mesmo contrato. Isso reduz acoplamento e permite Blueprint ou C++ conforme a necessidade.  
Fonte: https://dev.epicgames.com/documentation/en-us/unreal-engine/interfaces-in-unreal-engine

### SaveGame — adotar para o primeiro checkpoint
Criar classe de dados de save com versão de esquema e dados explícitos. Não salvar ponteiros de Actor como identidade persistente. Salvar IDs estáveis e restaurar estados no carregamento.

Campos iniciais sugeridos:
- SaveSchemaVersion
- CheckpointId
- PlayerTransform validado
- UnlockedAbilities[]
- ActivatedMechanisms[]
- OpenedShortcuts[]
- DiscoveredAreas[]
- EncounterFlags[]

A documentação da Epic descreve USaveGame, slots e gravação assíncrona; para uma sessão pequena, gravação simples pode ser suficiente inicialmente, mas a arquitetura deve permitir operação assíncrona.  
Fonte: https://dev.epicgames.com/documentation/unreal-engine/saving-and-loading-your-game-in-unreal-engine?application_version=5.9

## 2. Ferramentas de criação

| Ferramenta | Uso proposto | Licença / custo | Compatibilidade e ressalvas | Decisão |
|---|---|---|---|---|
| Blender | Modelagem, UV, rig simples, colisores e exportação FBX/glTF | GPL; aplicativo gratuito. A licença do aplicativo não obriga assets exportados a serem GPL. | Adequado para pipeline 3D; exige disciplina de escala, nomes, pivôs e LOD. | Adotar como ferramenta 3D principal. |
| Krita | Concept art, texturas pintadas, ícones e folhas de referência | GPLv3; uso comercial da arte criada é permitido. | Bom para pintura 2D; manter fontes editáveis e exportar PNG/TGA conforme o caso. | Adotar para arte 2D. |
| Poly Haven | HDRIs, materiais e modelos de apoio | Assets declarados CC0. | Verificar licença na página de cada asset e registrar origem/versão. Não usar assets genéricos como identidade visual final. | Fonte opcional de prototipagem. |
| Audacity | Edição, limpeza e montagem de efeitos/ambientes | GPLv2. | Adequado para edição simples; conferir licença de cada efeito importado separadamente. | Adotar para edição básica de áudio. |
| Unreal Engine 5.9 | Montagem, gameplay, iluminação e empacotamento | Termos próprios da Epic; não é software open-source. | O Editor ainda não está instalado/validado no ambiente do usuário. O projeto mira UE 5.9. | Motor-alvo, instalação pendente. |

Fontes de licença:
- Blender: https://www.blender.org/about/license/
- Krita: https://krita.org/pt-br/about/license/
- Poly Haven: https://polyhaven.com/pt-BR/license
- Audacity: https://manual.audacityteam.org/man/license.html

## 3. Regras de ingestão de assets

Todo asset externo precisa de registro em docs/ASSET_REGISTER.md antes de entrar no branch principal. Campos obrigatórios:
- nome e descrição;
- URL de origem;
- autor/criador, quando disponível;
- licença exata e URL da licença;
- data de aquisição;
- versão/hash do arquivo;
- alterações feitas;
- uso no jogo;
- atribuição exigida;
- responsável pela revisão.

Não aceitar:
- assets retirados de jogos comerciais;
- rip de modelos, mapas, áudio, fontes ou texturas de franquias;
- arquivos sem origem verificável;
- licenças “free” sem termos claros;
- conteúdo gerado por IA apresentado como propriedade exclusiva sem revisar termos do serviço e direitos de terceiros.

## 4. Pipeline de ambiente

1. Blockout em Unreal com formas simples e escala consistente.
2. Aprovação de fluxo espacial antes de modelagem detalhada.
3. Modelagem modular no Blender, com pivôs alinhados e nomes previsíveis.
4. UV e materiais com poucas texturas compartilhadas.
5. Exportação por módulo, mantendo colisão simples separada da malha visual quando necessário.
6. Importação em Unreal e configuração de colisão/LODs.
7. Registro de asset e revisão de licença.
8. Otimização visual depois que a rota estiver estável.

Para o hardware atual, priorizar malhas simples, materiais compartilhados, sombras econômicas, iluminação baked/static quando viável e resolução de textura moderada. Evitar assumir que Lumen, Nanite ou efeitos pesados serão aceitáveis na Intel UHD 630. A decisão final depende de medição no equipamento.

## 5. Skills e automação úteis

### Prioridade alta
- Unreal C++: Gameplay Framework, interfaces, componentes, SaveGame, Enhanced Input.
- Blender: modelagem modular, UV, exportação e organização de assets.
- Git: branches pequenos, commits rastreáveis e revisão de diffs.
- Python: validação de JSON, geração de relatórios e ferramentas de editor.
- QA de nível: grafo de salas, portais, IDs estáveis, estados de progressão e regressão.

### Prioridade média
- Krita: concept art e texturas.
- Audacity: edição de ambiência e efeitos originais.
- Ferramentas de captura: vídeos curtos para reproduzir defeitos e registrar aceites.

### Adiar
- Pipeline de captura de movimento complexo.
- Plugins pagos de combate ou inventário.
- Frameworks de multiplayer.
- Geração procedural do castelo inteiro.
- Sistemas de diálogo/dublagem extensos.

## 6. Compatibilidade e manutenção

- Preferir recursos nativos do UE 5.9 antes de adicionar plugins de terceiros.
- Antes de integrar plugin, confirmar suporte explícito à versão 5.9, atividade recente, licença, dependências e issues abertas.
- Não integrar plugins que exijam versões mais novas do Unreal sem prova de compatibilidade.
- Fixar versões de ferramentas externas no documento de pipeline.
- Manter assets-fonte fora de pastas geradas pelo Unreal; nunca depender apenas de Saved ou Intermediate.

## 7. Estado da implementação e próxima arquitetura

**Já adicionado ao branch:** interface C++ comum de interação, ação E no personagem, trace de câmera de 250 cm, gate articulado, componente de progressão, SaveGame versionado, subsistema de checkpoint e ator de checkpoint. O gerador do nível agora posiciona o checkpoint na Biblioteca Oeste. O arquivo world/initial-wing-progression.json registra IDs estáveis para capacidade, mecanismo, gate, atalho e áreas.

**Próximas implementações:**
1. Mecanismo de ressonância que concede Pulso de Eco e altera estado de gates.
2. Definir e inserir a geometria física do atalho no grafo e no greybox.
3. Descoberta de salas derivada do grafo e acionada por volumes/portais.
4. UI mínima de prompt, capacidade e mapa.
5. Migrar para Enhanced Input em alteração isolada.

Essa ordem estabelece o ciclo necessário sem construir inventário complexo antes de existir conteúdo que o justifique.

## 8. Limites desta pesquisa

A análise é documental. Nenhuma ferramenta foi instalada, nenhum plugin foi integrado e nenhuma performance foi medida. As licenças de assets devem ser verificadas individualmente no momento de aquisição. A instalação de Unreal 5.9 continua sendo dependência para compilar e gerar o mapa.
