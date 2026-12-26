# Catálogo de assets 3D gratuitos — Sino Mudo

Links verificados em 26/12/2026. Confirme a licença no pacote/arquivo LICENSE antes de redistribuir qualquer download.

## Arquitetura e props (OBJ/FBX/glTF)

| Pacote | Formatos | Licença declarada | Link |
|---|---|---|---|
| Kenney — Castle Kit | OBJ, FBX, glTF | CC0 1.0 | https://kenney-assets.itch.io/castle-kit |
| Quaternius — Medieval Village Pack | OBJ, FBX, Blend | CC0 | https://quaternius.com/packs/medievalvillage.html |
| Quaternius — Fantasy Props MegaKit | OBJ, FBX, Blend, glTF | CC0 conforme a página do pacote | https://quaternius.com/packs/fantasypropsmegakit |
| Quaternius — License | — | CC0 ou QAL por pacote; QAL impede revenda/redistribuição dos arquivos como assets isolados | https://quaternius.com/license |

## Catálogos com licença por modelo

- Poly Pizza: https://poly.pizza/ — licença varia por modelo; confirmar licença e atribuição na página individual.
- Sketchfab: https://sketchfab.com/ — filtrar por Downloadable e CC0/CC BY. CC BY exige crédito; CC BY-NC não serve para projeto comercial.
- Regras oficiais Sketchfab: https://sketchfab.com/developers/download-api/guidelines

## Conteúdo gratuito da Epic para Unreal

- Conteúdo gratuito oficial UE 5.9: https://dev.epicgames.com/documentation/en-us/unreal-engine/free-epic-games-content-for-unreal-engine
- Catálogo histórico Paragon: https://www.unrealengine.com/paragon?lang=en-US
- Infinity Blade Collection (anúncio histórico): https://www.unrealengine.com/blog/free-infinity-blade-collection-marketplace-release/

**Atenção:** conteúdo gratuito Fab/Epic não é CC0/MIT. Use dentro dos termos específicos da Epic/Fab. Disponibilidade pode mudar; filtrar Price > Free no Fab.

## Importação UE 5.9

1. Importe OBJ para Unreal/SinoMudoUE5/Content/SinoMudo/Meshes/.
2. Confirme escala, orientação Z-up, normais e colisão no importador.
3. OBJ/MTL são fontes, não assets runtime. O Editor cria os .uasset UStaticMesh.
4. C++ procura /Game/SinoMudo/Meshes/SM_*.SM_*. SM_GothicFloor é slot opcional; este lote não inclui piso separado.
5. Materiais são paleta de partida, não texturas PBR escaneadas nem medições físicas.
