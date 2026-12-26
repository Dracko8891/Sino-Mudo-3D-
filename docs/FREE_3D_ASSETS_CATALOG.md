# Catálogo de assets 3D gratuitos — Sino Mudo

Links oficiais conferidos em 26/12/2026. Verifique o arquivo de licença de cada download antes de redistribuir arquivos no repositório.

## Arquitetura medieval/gótica (OBJ/FBX/glTF, CC0)

| Pacote | Conteúdo e formatos | Licença | Link |
|---|---|---|---|
| Quaternius — Medieval Village Pack | 44 edifícios e props; OBJ, FBX, Blend | CC0 | https://quaternius.com/packs/medievalvillage.html |
| Quaternius — Modular Medieval Building Pack | 30 peças modulares de edifícios; OBJ, FBX, Blend | CC0 | https://quaternius.com/packs/modularmedievalbuildings.html |
| Quaternius — Buildings Pack | 9 edifícios; OBJ, FBX, Blend | CC0 | https://quaternius.com/packs/buildings.html |
| Quaternius — Medieval Village MegaKit | Mais de 300 peças de ambiente; OBJ, FBX, glTF; versão Standard com parte gratuita | CC0 | https://quaternius.com/packs/medievalvillagemegakit.html |
| Quaternius — Ultimate Buildings Pack | Edifícios modulares e variações; OBJ, FBX, Blend | CC0 | https://quaternius.com/packs/ultimatetexturedbuildings.html |
| Gothic-Like Structures | Estruturas góticas modulares; conjunto grande, cerca de 1,8 milhão de triângulos | CC0 indicado na página | https://getassetpack.com/asset/gothic-like-structures |

**Nota de desempenho:** Gothic-Like Structures é muito mais pesado que os meshes procedurais deste projeto. Exige triagem, LOD/decimação e teste de colisão antes de uso em tempo real.

## Limite do catálogo

Esta entrega cataloga apenas arquitetura e ambiente. Não inclui links de pacotes de personagens externos. O slot de Skeletal Mesh/AnimInstance no C++ está preparado para receber um personagem licenciado importado localmente.

## Importação UE 5.9

1. Importe os OBJ para Unreal/SinoMudoUE5/Content/SinoMudo/Meshes/.
2. Confirme escala, orientação Z-up, normais, colisão e geração de lightmap UV no importador.
3. OBJ/MTL são fontes, não assets runtime. O Editor cria os .uasset UStaticMesh.
4. C++ procura /Game/SinoMudo/Meshes/SM_*.SM_*. SM_GothicFloor é um slot opcional; este lote não inclui piso separado.
5. Materiais são uma paleta geométrica inicial, não texturas PBR escaneadas nem medições físicas.
