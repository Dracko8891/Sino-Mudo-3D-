# Conexão do Sino Mudo ao Unreal MCP (Editor local)

Este guia descreve a conexão do agente ao Editor Unreal aberto na máquina local. Nenhum runner de CI compila a Engine; a primeira compilação dos módulos ocorre na estação com o toolchain instalado.

## Compatibilidade e pré-requisitos

- Projeto C++ SinoMudoUE5 aberto no Unreal Engine 5.9.
- Toolchain C++ compatível com a plataforma (Visual Studio e Windows SDK no Windows).
- Node.js 22.14+ somente para usar o instalador CLI.
- Plugin IvanMurzak/Unreal-MCP em uma release cuja matriz declare suporte à build exata do Editor instalado.

A página principal do plugin informa validação até UE 5.9 Preview. Isso não garante automaticamente compatibilidade com toda build final ou patch de UE 5.9. Confira as notas da release antes da instalação.

## Instalação no projeto

No terminal, a partir da raiz do repositório:

~~~powershell
npx unreal-mcp-cli install-plugin ".\Unreal\SinoMudoUE5"
~~~

O instalador instala o plugin na pasta Plugins do projeto. Alternativamente, baixe uma release do repositório oficial e instale a estrutura do plugin em Unreal/SinoMudoUE5/Plugins/. Não reutilize binários de bridge de versões diferentes.

Abra Unreal/SinoMudoUE5/SinoMudo.uproject. No primeiro carregamento, o Editor pode solicitar a compilação dos módulos C++; faça isso somente na máquina local. Habilite o plugin em Edit > Plugins e reinicie quando solicitado.

## Conectar o agente

1. Com o projeto aberto, abra Tools > AI Game Developer (o rótulo pode variar por release).
2. Escolha Cloud para o serviço hospedado ou Custom para um servidor local/gerenciado.
3. Em modo local, use Start no painel e confira o endereço/estado exibido pelo plugin.
4. No cliente compatível, configure a conexão MCP com a URL e o transporte apresentados pelo painel.
5. Confirme que o Editor correto está conectado antes de executar ferramentas de mutação.

O plugin também documenta a CLI unreal-mcp-cli setup-mcp <agent> para gerar a configuração do cliente. Use o identificador suportado pela versão instalada e revise o arquivo gerado antes de iniciar o cliente.

## Segurança operacional

- Não grave tokens, chaves, cookies ou arquivos .env no Git.
- Prefira loopback (127.0.0.1) quando agente e Editor estiverem na mesma máquina.
- Não exponha a porta MCP na rede pública. Para acesso remoto, use túnel autenticado e restrição de origem.
- Comece por ferramentas de leitura/inspeção; habilite mutações apenas quando necessárias.
- Faça backup e revise diffs antes de alterar mapas, Blueprints, assets ou configurações.
- Desconecte o cliente e encerre o servidor ao terminar.

## Diagnóstico

- Painel ausente: confira instalação em Plugins, compatibilidade da release e erros de carregamento no Output Log.
- Sem cliente conectado: confira modo Cloud/Custom, estado do servidor, URL e transporte.
- Screenshot indisponível: não use execução -nullrhi quando precisar de renderização.
- Falha de compilação no primeiro boot: confira toolchain, build exata da Engine e erros do módulo no Output Log.

## Referências oficiais

- Plugin: https://github.com/IvanMurzak/Unreal-MCP
- Configuração: https://github.com/IvanMurzak/Unreal-MCP/blob/main/docs/CONFIGURATION.md
- Comandos CLI: https://github.com/IvanMurzak/Unreal-MCP/blob/main/cli/docs/commands.md
- Exemplo: https://github.com/IvanMurzak/Unreal-MCP-Example
