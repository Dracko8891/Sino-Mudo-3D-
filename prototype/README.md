# Sino Mudo — protótipo web jogável

Protótipo HTML5/Three.js leve para explorar no navegador a ala East Arsenal e a Câmara do Sino Final. Não exige Unreal Engine, compilação nativa, Node build ou servidor de aplicação.

## Vercel

- **Root Directory:** `prototype`
- **Framework Preset:** Other
- **Build Command:** vazio
- **Install Command:** vazio
- **Output Directory:** `.`
- Entry point servido automaticamente: `index.html`

O protótipo carrega Three.js 0.160.0 por import map/CDN, portanto o navegador precisa de acesso à internet.

## Controles

- `W A S D`: movimentação relativa à câmera.
- `Espaço`: pulo.
- Clique no cenário: captura do mouse; movimento do mouse controla a câmera.
- `E`: interagir/tocar o Sino Final quando estiver próximo.
- `Q`: pulso de eco; emite feedback visual e alerta inimigos próximos.
- `1`, `2`, `3`: selecionar 220, 440 e 660 Hz.
- Celular: joystick virtual, arrastar o cenário para girar a câmera e botões de pulo, sino, eco e frequência.

## Geometria de referência C++

A conversão usa metros e transforma Unreal `(X,Y,Z)` em Three.js `(X,Z,Y)`.

| Ambiente | Dimensões | Cota do piso |
|---|---:|---:|
| Threshold | 12 × 10 m | 0 m |
| Catalogue | 14 × 10 m | 0 m |
| Resonance Gallery | 14 × 12 m | +5 m |
| Silent Vault | 12 × 12 m | −3 m |
| Câmara do Sino Final | 18 × 22 m | −3 m |

As escadas preservam as definições C++: 12 degraus de 0 a +5 m e 18 degraus de +5 a −3 m. O portal entre Silent Vault e Câmara Final tem 5 m de vão, conforme os dois blockouts.

**Nota de navegação web:** alguns pares de paredes internas no C++ encostam no centro e fecham completamente as passagens. Para tornar o protótipo explorável sem alterar o C++, a versão web abre passagens internas de 3 m. As dimensões externas, cotas, escadas e portal final permanecem alinhados ao blockout.

## Performance e limites

- Sem sombras dinâmicas, Lumen, pós-processamento ou física pesada.
- Antialiasing desligado e pixel ratio limitado a 1.35.
- Geometria low-poly e materiais simples.
- Inimigos web usam estados simplificados de patrulha/investigação/alerta/perseguição acionados por passos e eco; não são uma simulação da IA C++.
- Os indicadores Humano/Lobo/Névoa/Morcego são HUD visual. As transformações completas continuam pertencendo à implementação C++.
- O Sino Final usa uma sequência web de frequências para concluir a demo; não substitui a implementação nativa do encontro.

Este protótipo é uma visualização jogável do blockout, não um build HTML5 exportado do Unreal Engine.
