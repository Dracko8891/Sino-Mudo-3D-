# Catálogo CC0 de assets 3D — Sino Mudo

Consulta do registro ToxSam em 26/12/2026. A licença do registro e a licença de cada coleção/modelo devem ser verificadas antes do uso. O script associado confirma CC0 no índice de projetos antes de aceitar um arquivo.

## ToxSam / Open Source 3D Assets — props de ambiente verificados

| Modelo | Coleção | Formato | URL direta |
|---|---|---|---|
| Barrel | Medieval Fair | GLB | https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/medieval-fair/Barrel.glb |
| Booth_Food01 | Medieval Fair | GLB | https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/medieval-fair/Booth_Food01.glb |
| Cart | Medieval Fair | GLB | https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/medieval-fair/Cart.glb |
| CenterPlatform | Medieval Fair | GLB | https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/medieval-fair/CenterPlatform.glb |
| Bench_01 | CA World | GLB | https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/ca-world/Bench_01.glb |
| Carpet_01 | CA World | GLB | https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/ca-world/Carpet_01.glb |
| Column_01 | CA World | GLB | https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/ca-world/Column_01.glb |
| Column_Base_01 | CA World | GLB | https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/ca-world/Column_Base_01.glb |

Os URLs acima foram encontrados nos JSON de metadados das coleções e apontam para arquivos GLB hospedados no repositório de modelos. O índice declara as coleções Polygonal Mind como CC0. Isso não comprova escala, colisão, topologia, otimização ou compatibilidade com UE; valide cada modelo no Editor antes de incorporá-lo ao mapa.

O script tools/asset_gen/fetch_cc0_models.py usa os mesmos índices remotos. Por segurança, opera em dry-run por padrão, limita-se a nomes explícitos de props de ambiente, confirma CC0, visibilidade, formato e host antes de baixar, e limita o tamanho individual do arquivo. Para gravar arquivos, execute com --download. Destino padrão: Unreal/SinoMudoUE5/Content/SinoMudo/Meshes/Environment/.

## Fontes de ambiente já catalogadas

| Fonte | Conteúdo | Licença/condição | Link |
|---|---|---|---|
| Quaternius Medieval Village Pack | Edifícios e props | CC0 | https://quaternius.com/packs/medievalvillage.html |
| Quaternius Modular Medieval Building Pack | Peças modulares | CC0 | https://quaternius.com/packs/modularmedievalbuildings.html |
| Quaternius Buildings Pack | Edifícios | CC0 | https://quaternius.com/packs/buildings.html |
| Kenney Castle Kit | Peças modulares | CC0 indicado no pacote; conferir no arquivo baixado | https://kenney.nl/assets/castle-kit |
| Kenney Fantasy Town Kit | Construções e props | CC0 indicado no pacote; conferir no arquivo baixado | https://kenney.nl/assets/fantasy-town-kit |
| Poly Pizza | Biblioteca low-poly | Licença individual por modelo; não presumir CC0 | https://poly.pizza/ |
| Fab Paragon Agora / Monolith | Ambiente Unreal | Gratuito sob a EULA exibida no listing; não é CC0 | https://www.fab.com/listings/6f401fb5-88b5-41b4-bf1b-62321414e1f0 |

## Importação UE 5.9

OBJ/MTL/GLB são fontes, não assets runtime prontos. Importe pelo Editor, confirme orientação, escala, normais, colisão e LODs e salve os UAssets localmente. O CI não compila Unreal nem cria UAssets.

O importador Unreal existente já inclui as pastas Meshes/Equipment e UI/Icons; essa capacidade foi inspecionada e não foi duplicada.
