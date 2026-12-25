# Sino Mudo — especificação original de personagem e animação

**Versão:** 0.1  
**Personagem:** O Afinador (codinome de produção)  
**Status:** protótipo procedural de peças estáticas adicionado ao C++; animações esqueléticas finais não existem ainda.

## 1. Estado atual

O personagem C++ usa primitivas do próprio Unreal como proxy visual. Foi adicionado um ciclo procedural leve:
- pernas alternam rotação conforme velocidade horizontal;
- braços fazem contrabalanço;
- torso e cabeça recebem respiração sutil em repouso;
- pose aérea simplificada muda conforme subida/descida;
- restauração de checkpoint é independente da animação.

Também há um gesto procedural curto de alcance do braço esquerdo quando uma interação válida é iniciada. Isso não é um rig, não é um Animation Blueprint e não deve ser apresentado como animação final. A rotação das peças estáticas é apenas uma prévia para validar timing e leitura de movimento.

## 2. Convenção de rig

Nome do esqueleto: SKEL_Afinador.

Hierarquia-alvo:
- root
  - pelvis
    - spine_01
      - spine_02
        - neck
          - head
        - clavicle_l
          - upperarm_l
            - lowerarm_l
              - hand_l
              - resonance_device
        - clavicle_r
          - upperarm_r
            - lowerarm_r
              - hand_r
    - thigh_l
      - calf_l
        - foot_l
    - thigh_r
      - calf_r
        - foot_r

Regras:
- Root alinhado ao chão e ao eixo X forward do Unreal.
- Escala de personagem configurada em centímetros.
- Retarget compatível com UE5 Manny/Quinn, mas malha, roupa e proporções originais.
- Instrumento de ressonância é socket/prop separado, não fundido à mão.
- Sem simulação de tecido no primeiro recorte.

## 3. Biblioteca inicial de animações

| Nome | Duração alvo | Loop | Observação |
|---|---:|---|---|
| AFIN_Idle_Breath | 3,2 s | Sim | respiração e peso assimétrico |
| AFIN_Idle_Listen | 2,4 s | Sim | cabeça inclina e mão aproxima do instrumento |
| AFIN_Walk_Fwd | 0,95 s | Sim | passada contida, sem balanço exagerado |
| AFIN_Run_Fwd | 0,68 s | Sim | inclinação moderada e braços compactos |
| AFIN_Start_Move | 0,24 s | Não | transferência de peso antes da passada |
| AFIN_Stop_Move | 0,28 s | Não | desaceleração e recuperação do equilíbrio |
| AFIN_Pivot_L90 | 0,30 s | Não | giro curto à esquerda |
| AFIN_Pivot_R90 | 0,30 s | Não | giro curto à direita |
| AFIN_Jump_Start | 0,22 s | Não | compressão e impulso |
| AFIN_Jump_Loop | variável | Sim | pose aérea compacta |
| AFIN_Land_Soft | 0,32 s | Não | joelhos absorvem o impacto |
| AFIN_Interact_Checkpoint | 1,10 s | Não | mão esquerda aproxima o instrumento do núcleo |
| AFIN_EchoPulse_Cast | 0,85 s | Não | anéis do instrumento alinham e pulso é emitido |
| AFIN_EchoPulse_Recovery | 0,40 s | Não | braço retorna à guarda neutra |
| AFIN_Stagger_Short | 0,38 s | Não | recuo legível e breve; sem reação gráfica |

Durações são metas de animação, não assets existentes.

## 4. Máquina de estados do Animation Blueprint

### Locomotion State Machine
- Idle ↔ Start ↔ Locomotion
- Locomotion usa Blend Space 1D por velocidade para a primeira versão.
- Stop retorna ao Idle.
- Jump Start → Jump Loop → Land → Locomotion/Idle.
- Pivot é montado por cima da locomoção quando a mudança de direção excede o limite configurado.

### Action Layer
- Interact Checkpoint: slot UpperBody, preserva deslocamento mínimo.
- EchoPulse Cast: slot FullBody no primeiro protótipo para sincronizar braço e emissão.
- Stagger Short: prioridade sobre ações não essenciais; não cancelar checkpoint save já concluído.

### Variáveis
- Speed2D
- Direction
- bIsFalling
- bIsAccelerating
- bIsInteracting
- bIsCastingEcho
- bHasEchoPulse
- MovementMode

## 5. Regras de transição e cancelamento

- Não iniciar interação se personagem estiver no ar ou sem alvo válido.
- Interação com checkpoint pode ser interrompida antes do frame de confirmação; após o save retornar sucesso, o feedback deve permanecer.
- Pulso de Eco tem início, frame de emissão e recuperação; o efeito Niagara usa notify/sincronização, não temporizador solto.
- Land tem prioridade sobre locomotion por breve janela.
- Não permitir dois montages de ação principal simultâneos.
- Blend de retorno nunca deve teletransportar root nem deslocar a cápsula.

## 6. Eventos de animação

| Notify | Evento | Uso |
|---|---|---|
| AN_EchoPulse_Emit | emitir sinal de gameplay | sincroniza Niagara e consulta mecanismos |
| AN_Checkpoint_Confirm | feedback visual/sonoro | ocorre após confirmação do save, não antes |
| AN_Footstep_Left/Right | evento de passo | superfície determina variação sonora |
| AN_Land_Impact | evento de aterrissagem | poeira mínima e som por material |

Gameplay não deve depender exclusivamente de notify de animação para salvar progresso. O subsistema de save é autoridade; a animação apenas apresenta a ação.

## 7. Plano de produção

1. Criar malha base original e roupas em peças separadas.
2. Rig humanoide com pivôs e pesos limpos.
3. Retarget de locomotion temporária apenas como ferramenta interna, sem copiar identidade visual.
4. Produzir idle, walk, run, jump, land e interação com checkpoint.
5. Criar Animation Blueprint e testar transições.
6. Produzir EchoPulse Cast e conectar o notify à mecânica.
7. Capturar vídeo de comparação e revisar foot sliding, clipping, root drift e latência de resposta.

## 8. Critérios de qualidade

- Pés não deslizam em idle.
- Pés mantêm contato coerente em walk/run.
- Mãos alcançam o instrumento sem atravessar o torso.
- O instrumento permanece preso ao socket correto.
- A silhueta e a direção do movimento são legíveis de costas e em câmera lateral.
- Interações não alteram a posição da cápsula inesperadamente.
- A animação não mascara a confirmação real do salvamento.
- O custo de esqueleto, materiais e efeitos cabe no perfil de hardware alvo.

## 9. Manifesto de animações

O arquivo `art/character/afinador/animation_manifest.json` mantém IDs, durações-alvo, estados e notifies em formato legível por ferramenta. Ele é um contrato de produção; não significa que os clips existam.

## 10. Pendências explícitas

- Malha final, UVs, texturas e LODs.
- Rig e skin weights.
- Animation Sequences e Animation Blueprint.
- Montages e Animation Notifies.
- Niagara do Pulso de Eco.
- UI e áudio de confirmação.
- Compilação Unreal e avaliação visual em runtime.
