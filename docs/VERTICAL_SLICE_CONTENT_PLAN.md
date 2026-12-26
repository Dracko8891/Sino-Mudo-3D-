# Sino Mudo — plano de conteúdo da primeira vertical slice

**Status:** proposta de design para implementação.  
**Área-base:** ala inicial de dois pisos descrita em world/initial-wing.json.  
**Meta:** transformar o blockout atual em um pequeno ciclo de exploração, descoberta, alteração do mundo e retorno.

## 1. Premissa narrativa do recorte

O protagonista chega a uma ala cerimonial de um castelo onde o sino central deixou de produzir som. A ala continua funcional em partes, mas seus mecanismos de orientação e travamento estão fora de sincronia. O jogador aprende a situação observando instrumentos, inscrições e respostas ambientais.

O texto é provisório. Nenhum personagem, nome, fala ou evento é derivado de uma franquia existente.

## 2. Objetivos de experiência

1. Ensinar movimento e leitura de espaço sem tutorial extenso.
2. Fazer o jogador reconhecer o Grande Salão como marco central.
3. Apresentar uma barreira compreensível que não pode ser resolvida na primeira visita.
4. Introduzir uma capacidade de exploração com uso legível.
5. Reabrir uma rota já vista e criar um atalho útil.
6. Fechar o recorte em um ponto de registro com progresso preservado.

## 3. Rota proposta

| Ordem | Espaço existente | Função dramática e de jogo |
|---:|---|---|
| 1 | Vestíbulo de Entrada | Entrada, orientação inicial e primeiro marco visual. |
| 2 | Grande Salão | Hub de leitura espacial; apresenta estrutura vertical e direção da ala. |
| 3 | Biblioteca Oeste | Pistas sobre a acústica do edifício e ponto de registro. |
| 4 | Arsenal Leste | Primeiro bloqueio físico/ambiental e encontro introdutório. |
| 5 | Capela Norte | Sala de mecanismo; aquisição do Pulso de Eco. |
| 6 | Passarela Norte | Primeiro uso da capacidade em elemento arquitetônico. |
| 7 | Galeria Leste | Abre a rota de retorno e revela atalho para o salão. |
| 8 | Grande Salão | Releitura do hub; alteração visual confirma o progresso. |

A ordem exata deve ser ajustada ao layout e às conexões físicas. A tabela é fluxo de design, não prova de que as passagens já existem no mapa gerado.

## 4. Mecânica central: Pulso de Eco

**Função:** emitir uma leitura temporária do ambiente que revela inscrições, marcas de vibração e estados de mecanismos próximos.

Regras propostas:
- Não causa dano e não substitui o sistema de combate.
- Tem alcance curto e feedback visual/sonoro discreto.
- Só revela objetos preparados para responder à ressonância.
- Não revela segredos arbitrários através de paredes sem pista.
- Pode ativar um mecanismo simples quando o jogador encontra posição e sequência corretas.
- O primeiro uso é seguro e guiado; os usos seguintes exigem interpretação de pistas.

**Uso no recorte:** uma marca na Capela Norte ensina a reconhecer o padrão. Na Galeria Leste, o mesmo vocabulário visual indica um mecanismo que libera o atalho.

## 5. Bloqueio, recompensa e atalho

### Bloqueio inicial
Uma passagem lateral na ala leste permanece fechada por um mecanismo de contraponto. A primeira visita mostra:
- símbolo incompleto;
- resposta ambiental curta quando o jogador interage;
- pista visual apontando para a Capela;
- nenhuma punição por tentar antes de obter a capacidade.

### Recompensa
O jogador obtém o Pulso de Eco na Capela Norte após resolver um mecanismo ambiental simples. A aquisição muda a leitura do mundo, não apenas um número abstrato.

### Atalho
Com o Pulso de Eco, o jogador ativa o mecanismo na Galeria Leste. Uma conexão de retorno ao Grande Salão é liberada. O atalho deve ser fisicamente representado por porta, ponte retrátil ou passagem mecânica; não por teleporte invisível.

## 6. Encontro introdutório: Vigia Oco

**Papel:** ensinar observação e resposta, não testar reflexos avançados.

Estados de alto nível:
1. **Vigília:** permanece em posição e observa o jogador.
2. **Sinalização:** comunica a ação seguinte com antecedência clara.
3. **Compromisso:** executa uma ação curta com janela de resposta legível.
4. **Recuperação:** oferece oportunidade de reposicionamento.
5. **Reinício:** retorna ao ciclo se o jogador se afastar.

Requisitos:
- Arena com espaço suficiente e sem colisores invisíveis.
- Nenhuma ação inevitável.
- Sinais visuais e sonoros redundantes.
- Duração curta.
- O encontro deve poder ser evitado ou encerrado sem bloquear a exploração essencial.
- Sem animações gráficas ou efeitos explícitos de ferimento.

## 7. Ponto de registro: Câmara de Afinação

Funções:
- Salvar checkpoint e estado do recorte.
- Mostrar feedback claro de registro.
- Servir como referência espacial recorrente.
- Não oferecer transporte no primeiro recorte.

Dados persistentes mínimos:
- identificador do checkpoint;
- área atual e posição segura;
- transformação segura do próprio checkpoint para fallback caso a posição exata do jogador fique bloqueada;
- Pulso de Eco adquirido;
- mecanismo da Capela resolvido;
- atalho da Galeria Leste aberto;
- áreas descobertas;
- estado do encontro introdutório, se sua resolução for persistente.

## 8. Estados de progressão

| Estado | Pulso de Eco | Mecanismo da Capela | Atalho Leste | Resultado |
|---|---:|---:|---:|---|
| S0 — Chegada | Não | Não | Fechado | Exploração inicial e leitura de pistas. |
| S1 — Pista encontrada | Não | Não | Fechado | Jogador sabe que precisa investigar a Capela. |
| S2 — Capacidade adquirida | Sim | Sim | Fechado | Retorno à ala leste torna-se significativo. |
| S3 — Circuito aberto | Sim | Sim | Aberto | Loop espacial está completo. |
| S4 — Registro | Sim | Sim | Aberto | Progresso persiste no checkpoint. |

## 9. Interface e feedback

- Prompt contextual curto: verbo + objeto.
- Ícone/forma consistente para mecanismos de ressonância.
- Estado de barreira legível: desconhecido, compreendido, ativável, aberto.
- Indicador discreto de capacidade adquirida.
- Mapa revela salas visitadas, mas não mostra segredos não descobertos.
- Opções para reduzir tremor de câmera, flashes e intensidade de efeitos.

## 10. Conteúdo que não entra ainda

- Segunda configuração global do castelo.
- Grande árvore de atributos.
- Catálogo extenso de equipamento.
- Vários chefes.
- Sistema de criação/forja.
- Transporte entre dezenas de salas.
- Cutscenes longas e dublagem.
- Mundo exterior contínuo.

Esses sistemas aumentariam o custo sem provar o ciclo central.

## 11. Critérios de aceite de design (não são testes executados)

- O jogador consegue explicar por que a passagem estava bloqueada.
- A capacidade nova tem uso claro e não serve apenas como chave disfarçada.
- O retorno altera a topologia e reduz caminho repetido.
- O Grande Salão funciona como marco reconhecível.
- O mapa não promete ligações inexistentes.
- O checkpoint registra capacidade, mecanismo, atalho e posição segura.
- A rota principal permanece compreensível sem explorar todos os segredos.

## 12. Handoff por disciplina

- **DES-01:** revisar topologia e declarar os portais físicos do atalho.
- **DES-02:** definir regras de resposta do encontro em linguagem de estados.
- **DES-03:** escrever pistas ambientais e textos curtos para Capela, Biblioteca e mecanismo.
- **ENG-02:** propor dados de estado para gates, mecanismos e descoberta de áreas.
- **ENG-03:** selecionar subsistemas Unreal e fluxo de persistência.
- **ART-01/03:** definir silhueta, material e feedback visual de ressonância.
- **ART-02:** especificar o Vigia Oco em silhueta e animação, sem asset final nesta fase.
- **AUD-01:** desenhar assinatura sonora original para pista, pulso e confirmação.
- **PROD-03:** manter rastreabilidade entre este plano, grafo espacial e implementação.
- **QA-01/02/03:** preparar casos futuros; execução está deliberadamente adiada.

## 13. Decisões ainda abertas

- Nome final do protagonista.
- Motivo histórico do silêncio do sino.
- Se o Pulso de Eco é capacidade permanente ou ferramenta recarregável.
- Forma arquitetônica exata do atalho leste.
- Se o encontro introdutório é obrigatório ou opcional.

Premissa adotada para seguir sem bloqueio: Pulso de Eco é capacidade permanente obtida na Capela; o atalho é uma passagem mecânica de mão dupla; o encontro do Vigia Oco é opcional.

## 14. Fluxo de salvamento e recuperação implementado em fonte

1. O jogador interage com a Câmara de Afinação usando E.
2. O ator chama o subsistema de SaveGame com ID estável, posição atual e transformação segura de fallback junto ao checkpoint.
3. O subsistema valida jogador, componente de progressão e ID.
4. Antes de substituir o slot principal, tenta preservar a última gravação válida no slot de backup.
5. A nova gravação registra versão do esquema, geração, horário UTC, transformação do jogador, fallback e coleções de progressão.
6. Ao iniciar, o personagem tenta restaurar automaticamente o slot principal; se inválido, tenta o backup.
7. Se a posição exata estiver bloqueada, tenta a posição segura do checkpoint. Se ambas estiverem bloqueadas, não aplica os arrays de progresso e registra falha.
8. A tecla R permite repetir manualmente a recuperação.

**Estado:** código C++ adicionado; não compilado nem executado no Unreal Editor. O feedback de sucesso/falha já tem uma camada HUD nativa simples; a camada visual final continua pendente.
