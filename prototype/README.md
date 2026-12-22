# Protótipo arquitetônico — Sino Mudo 3D

Este protótipo é um **visualizador de blockout arquitetônico**, não é ainda o jogo executável nem o projeto Unreal Engine.

## Abrir

O arquivo `index.html` usa Three.js ES modules via CDN. Abra-o por um servidor HTTP ou publique a pasta por GitHub Pages. É necessário acesso à internet para carregar a biblioteca Three.js.

## Controles

- Arrastar com mouse/toque: orbitar a câmera.
- Roda/pinça: aproximar e afastar.
- Todos os níveis / Nível 0 / Nível +1: isolar pavimentos.
- Perspectiva / Vista superior / Vista lateral: mudar câmera.
- Selecionar uma superfície de piso: ler a ficha do ambiente.
- Etapa anterior / Próxima etapa: percorrer a rota de exploração 3D, com realce do ponto atual.
- Toque/clique em um marcador da rota: selecionar diretamente aquela etapa.

## Rota de exploração 3D

A rota é carregada de `world/initial-wing-exploration.json` e desenhada sobre o blockout:
- 11 nós espaciais e 14 etapas de exploração.
- Marcadores numerados pela ordem das etapas.
- Linha de percurso que passa pelos portais registrados no grafo e segue os 29 pontos centrais dos degraus da escadaria.
- Realce do ponto atual, seleção direta dos marcadores e descrição do objetivo da etapa.
- Isolamento visual por pavimento.

A rota é uma visualização de navegação e orientação. Não comprova colisão, largura útil, passagem de personagem, câmera ou navegação em runtime.

O arquivo `world/exploration-progression.json` registra a proposta de progressão por capacidades, gates, atalhos e estado alternativo. As regiões além da ala inicial são conceituais, sem geometria ou coordenadas aprovadas; esse grafo não é ainda um sistema de progressão jogável.

## O que está representado

- Ala inicial com dois níveis.
- Grande salão com vazio vertical central.
- Galerias laterais no nível superior.
- Escadaria monumental de conexão.
- Duas torres com lajes em cotas distintas.
- Áreas nomeadas para inspeção.

## Limitações conhecidas

- Geometria em bloco cinza; sem arte final, colisão de jogo ou personagem controlável.
- Escadaria e conexões são representações arquitetônicas; a navegação física ainda precisa ser implementada no motor definitivo.
- As medidas são unidades de protótipo e precisam de escala humana validada.
- O modelo deriva do conceito original Sino Mudo, sem copiar mapas ou assets de franquias existentes.

## Critério da próxima revisão

Confirmar continuidade espacial, posição relativa entre pisos, leitura do átrio, largura de circulação, alinhamento dos degraus e possibilidade de dividir o castelo em setores/streaming cells.

## Staircase geometry

The current stair blockout uses 29 risers across a provisional 5.0 m floor-to-floor transition, with 0.30 m treads and a 2.7 m flight width. The upper east gallery is split into separate platforms to leave a modeled stairwell opening. These are blockout dimensions and remain subject to architectural and traversal review.

## Continuous validation

Pushes to `prototype/`, `world/` or `tests/` trigger the independent GitHub Actions validation workflow. Publishing to GitHub Pages is a separate manual workflow because Pages is not yet enabled for this repository.

## Interactive 3D playtest

Open `playtest.html` through the same HTTP server used for the viewer. This is an experimental playable blockout, separate from the architectural inspection page.

- WASD / arrow keys: move the player on desktop.
- Touch D-pad: hold a direction to move on mobile; the Interagir button activates nearby points.
- E: interact with the chapel discovery and the archive seal marker.
- R: restart the session.
- J / K / Space / Q: light combo, heavy attack, dodge and Pulso de Ressonância.
- The player can walk through the initial wing and climb the east staircase.
- The live diagnostics report player coordinates, floor, blocked movement attempts, the last boundary hit, ability count and world state.
- The archive gate changes its logical status after the chapel ability is acquired. The archive itself remains conceptual and is not rendered as a physical room.

The browser test in `tests/playtest-browser.mjs` launches Chromium and checks renderer startup, keyboard movement, boundary blocking, stair ascent/descent, chapel interaction, gate-state feedback and the experimental combat loop. Passing verifies this browser blockout only; it does not certify final-engine collision, controller feel, authored animation, production hitboxes or conceptual regions.


## Combat sandbox — experimental, not final-engine gameplay

The browser playtest now includes an original training enemy, the Guardião, in the Grande Salão and a first-pass combat loop:

- J: three-step light attack chain (18 / 22 / 28 prototype damage).
- K: heavy attack (42 prototype damage).
- Space: directional dodge with an 820 ms defensive window.
- Q: Pulso de Ressonância, unlocked after acquiring Escuta de Ressonância; costs 40 resource and applies a short interrupt.
- The Guardião has an idle / telegraph / attack / recovery / hit / defeated state flow and one close-range attack.
- HUD diagnostics expose player health, resource, enemy health/state and last action.

All values are provisional test tuning, not final combat balance. The enemy and player are primitive meshes; there are no authored combat animations, final hitboxes, lock-on, save system, audio, or Unreal implementation. The browser test verifies deterministic state transitions and input handling only; human play-feel and final-engine collision remain unvalidated.
