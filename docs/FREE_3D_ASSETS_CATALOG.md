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

## Fontes adicionais verificadas (26/12/2026)

| Fonte | Conteúdo útil | Licença/condição | Link oficial |
|---|---|---|---|
| Kenney — Castle Kit | Peças modulares de castelo | CC0 indicado na página do pacote; conferir novamente no ZIP | https://kenney.nl/assets/castle-kit |
| Kenney — Fantasy Town Kit | Construções e props de fantasia medieval | CC0 indicado na página do pacote; conferir novamente no ZIP | https://kenney.nl/assets/fantasy-town-kit |
| Poly Pizza | Biblioteca de modelos low-poly | A licença é individual por modelo: CC0, CC-BY ou outra. Não presumir CC0 para o catálogo inteiro | https://poly.pizza/ |
| Fab — Paragon: Agora and Monolith Environment | Mais de 500 peças de cenário e efeitos para Unreal | Gratuito; usar sob a licença/EULA apresentada no listing ao adquirir | https://www.fab.com/listings/6f401fb5-88b5-41b4-bf1b-62321414e1f0 |
| Epic — Free Epic Games Content | Índice oficial de conteúdo gratuito, incluindo personagens e ambientes Paragon/Infinity Blade | Filtrar por Price > Free no Fab; licença exibida na aquisição | https://dev.epicgames.com/documentation/unreal-engine/free-epic-games-content-for-unreal-engine |

Referências oficiais de verificação: Kenney disponibiliza kits por página individual; Poly Pizza informa que cada modelo mantém sua própria licença; Epic documenta o filtro Free no Fab e o catálogo legado Paragon/Infinity Blade. A presença no Fab não significa licença CC0. Não copiar assets de terceiros para este repositório sem conferir a EULA aplicável e os direitos de redistribuição.

- Quaternius Medieval Village Pack: https://quaternius.com/packs/medievalvillage.html (CC0, OBJ/FBX/Blend).
- Quaternius Modular Medieval Building Pack: https://quaternius.com/packs/modularmedievalbuildings.html (CC0, OBJ/FBX/Blend).
- Quaternius Modular Dungeon Pack: https://quaternius.com/packs/medievaldungeon.html (CC0, OBJ/FBX/Blend).
- Quaternius Fantasy Props MegaKit: https://quaternius.com/packs/fantasypropsmegakit.html (CC0; FBX/OBJ/glTF).

## Limite do catálogo

Esta entrega cataloga apenas arquitetura e ambiente. Não inclui links de pacotes de personagens externos. O slot de Skeletal Mesh/AnimInstance no C++ está preparado para receber um personagem licenciado importado localmente.

## Importação UE 5.9

1. Importe os OBJ para Unreal/SinoMudoUE5/Content/SinoMudo/Meshes/.
2. Confirme escala, orientação Z-up, normais, colisão e geração de lightmap UV no importador.
3. OBJ/MTL são fontes, não assets runtime. O Editor cria os .uasset UStaticMesh.
4. C++ procura /Game/SinoMudo/Meshes/SM_*.SM_*. SM_GothicFloor é um slot opcional; este lote não inclui piso separado.
5. Materiais são uma paleta geométrica inicial, não texturas PBR escaneadas nem medições físicas.

## Importação automática dos cinco modelos próprios

O script `Unreal/SinoMudoUE5/Scripts/import_gothic_obj_assets.py` importa os cinco OBJ/MTL para `/Game/SinoMudo/Meshes/` usando o pipeline do Editor Unreal 5.9. Ele preserva assets existentes por padrão e gera `Saved/Logs/GothicAssetImportReport.json`.

Execução dentro do Editor:
1. Abra `Unreal/SinoMudoUE5/SinoMudo.uproject` na Unreal Engine 5.9.
2. Confirme que PythonScriptPlugin e EditorScriptingUtilities estão habilitados (já declarados no `.uproject`).
3. Abra **Window > Developer Tools > Output Log**.
4. Execute: `py "CAMINHO_ABSOLUTO_DO_REPOSITORIO/Unreal/SinoMudoUE5/Scripts/import_gothic_obj_assets.py"`.
5. Confirme os cinco Static Meshes no Content Browser, em `Content/SinoMudo/Meshes/`, e consulte `Saved/Logs/GothicAssetImportReport.json`.

O script não sobrescreve assets existentes. Para reimportação intencional, defina `SINO_MUDO_FORCE_REIMPORT=1` no ambiente do processo do Editor antes de iniciá-lo. A importação cria `.uasset` localmente; esses binários não são gerados nem commitados pelo CI.
