<!--
Copyright (c) 2025 HIGH CODE LLC

TentacleOS is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

TentacleOS is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with TentacleOS. If not, see <https://www.gnu.org/licenses/>.
-->

# TentacleOS PC Preview

Port para Windows do preview HLE do firmware original TentacleOS. O projeto exibe a interface original do firmware em uma janela no PC, incluindo inicialização, telas de configuração, menu, ícones e imagens. O preview não exige o aparelho High Boy.

**Nome sugerido para o repositório:** TentacleOS-PC-Preview

> **Este é um port comunitário feito por Meresye. Não é um produto oficial da HighCode e não substitui nem altera o firmware para o aparelho físico.**

## Download para Windows

Baixe o pacote portátil da versão **1.0.6**:

[**TentacleOS PC Preview 1.0.6 — Windows x64 (ZIP)**](release/TentacleOS-PC-Preview-Windows-x64-v1.0.6.zip)

1. Extraia o ZIP inteiro para uma pasta.
2. Mantenha o executável junto aos arquivos DLL e à pasta assets.
3. Abra TentacleOS-PC-Preview.exe.

Não mova o EXE para fora da pasta extraída. O programa carrega as DLLs e os assets originais ao lado dele.

## Créditos e autoria

- **Firmware TentacleOS original, interface, arte e assets:** [High Code / HighCodeh no GitHub](https://github.com/HighCodeh) e colaboradores do projeto.
- **Repositório oficial do firmware:** [HighCodeh/TentacleOS](https://github.com/HighCodeh/TentacleOS).
- **Port para PC/Windows, integração HLE e pacote de distribuição:** **Meresye**.

Os créditos, avisos de copyright e licença dos arquivos originais permanecem com seus autores. Este repositório identifica explicitamente o trabalho comunitário de port sem reivindicar autoria do firmware original.

## O que o preview mostra

- O fluxo de inicialização e as 12 etapas iniciais do firmware.
- A interface LVGL original compilada para o simulador host HLE.
- Menu, configurações, textos, imagens, fontes, frames e ícones originais incluídos no pacote.
- Navegação pelo teclado para explorar as telas.

O firmware é renderizado em resolução lógica de 240 × 320. A janela pode ser redimensionada; o conteúdo continua usando o layout do dispositivo.

## Teclas

| Ação | Teclas |
| --- | --- |
| Navegar | Setas ou W, A, S, D |
| Confirmar / avançar | Enter ou Space |
| Voltar | Backspace ou Escape |
| Fechar o preview | Ctrl+Q ou o botão de fechar da janela |

Na primeira execução, use Enter para percorrer as telas iniciais mantendo as opções padrão. A configuração do aparelho físico não é necessária para chegar ao menu do preview.

## Limites do preview

O HLE fornece armazenamento local simulado e respostas de software para que a interface possa ser explorada. Ele não conecta ao hardware High Boy. Portanto, ações que dependem de rádio, periféricos ou do aparelho não executam operações reais.

Wi-Fi, Bluetooth/BLE, NFC, RFID, Sub-GHz, LoRa, BadUSB/USB, GPIO, sensores, LEDs, áudio, cartões SD físicos, atualização de firmware e comunicação com o coprocessador não estão disponíveis neste preview. Telas podem mostrar estados simulados ou indisponibilidade de hardware.

**Não use este pacote para gravar firmware nem como ferramenta de teste de rádio.** Para usar esses recursos, é necessário o aparelho compatível e o firmware próprio do dispositivo.

## Compilar o preview no Windows

O executável pronto é a forma recomendada de experimentar o projeto. Para reconstruí-lo a partir do código:

1. Use Windows 10/11 de 64 bits.
2. Instale MSYS2 com o ambiente UCRT64, incluindo CMake, GCC/G++, Ninja, SDL2 e LZ4.
3. Instale uma versão nativa do Python para Windows.
4. Abra PowerShell na raiz do repositório e execute:

    powershell -ExecutionPolicy Bypass -File .\tools\hle\package_windows.ps1

O script converte os assets do firmware, configura e compila o alvo HLE e cria o pacote Windows em release. No primeiro build, o CMake pode baixar dependências upstream como LVGL e cJSON; é necessária conexão à internet. Para indicar outra instalação MSYS2:

    powershell -ExecutionPolicy Bypass -File .\tools\hle\package_windows.ps1 -MsysRoot 'D:\msys64'

Veja também [tools/hle/LEIA-ME-Windows.md](tools/hle/LEIA-ME-Windows.md).

## Estrutura principal

- firmware_p4/ — firmware principal ESP32-P4 e assets originais.
- firmware_c5/ — firmware do coprocessador ESP32-C5.
- common/ — arquivos compartilhados entre os firmwares.
- tools/hle/ — simulador host, stubs de hardware e integração SDL/LVGL.
- tools/png_to_bin/ — conversão dos assets usados pelo firmware.
- docs/ — documentação do projeto.
- release/ — pacote portátil pronto para Windows x64.

Dados de execução, builds locais, chaves de desenvolvimento e armazenamento de teste não fazem parte deste pacote-fonte público.

## Licença

O firmware TentacleOS original é distribuído sob **GNU GPL-3.0-or-later**. Consulte [LICENSE](LICENSE) e preserve os avisos de copyright ao redistribuir ou modificar o código. O pacote Windows inclui o código-fonte correspondente ao port e os assets necessários ao preview.

## English summary

Community Windows PC preview/port of the original TentacleOS HLE interface. **Port and packaging by Meresye.** Original firmware, UI artwork, assets and upstream project are credited to [High Code / HighCodeh](https://github.com/HighCodeh) and the [official TentacleOS repository](https://github.com/HighCodeh/TentacleOS). Hardware-dependent actions are unavailable; this is a visual and navigable firmware preview.