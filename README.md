# Arquedy Mini

**Pet virtual de mesa para ESP32-C3 • Firmware 0.9.2 em testes**

Um rosto animado ocupa o display de 1,44″. Dois botões controlam o pet, os jogos e as ferramentas da rotina. O pet continua funcionando sem internet. Na rede local, o navegador do celular permite ajustar a personalidade, consultar o progresso e exportar um backup.

![Prévia dos 28 estados e expressões do rosto, gerada pelo código de desenho](ArquedyMini/Expressoes.png)

[Guia de instalação e diagnóstico](LEIA-ME.md) · [Controles](ArquedyMini/README.md) · [Desenvolvimento e testes](DESENVOLVIMENTO.md)

## Novidades da 0.9.2

- **Clima** com previsão e aviso de chuva para a próxima hora. A cidade padrão é São Paulo e pode ser alterada em Private.h.
- **São Paulo FC** com os próximos jogos e últimos resultados. **Notícias** com manchetes e resumos do g1.
- Personalidades mais curtas sem repetição consecutiva. Animações a cada 5 a 20 segundos, raiva temporária e tristeza gradual.
- Inclui os modos Mesa e Portátil, hibernação e desligamento com verificação da gravação da versão 0.9.1. No rosto, segure B por 3 segundos e solte para abrir Energia.

Nas telas online, A avança e B atualiza. Para receber previsões regulares, mantenha o modo Mesa. Consulte [fontes, privacidade, intervalos e testes](LEIA-ME.md). O uso simultâneo de BLE e HTTPS ainda precisa de teste físico.

## Primeira gravação

1. Baixe o projeto em **Code → Download ZIP**, extraia a pasta inteira e abra [ArquedyMini.ino](ArquedyMini/ArquedyMini.ino) no Arduino IDE. Mantenha os arquivos da pasta juntos.
2. No gerenciador de placas, instale **esp32 by Espressif Systems**. A referência usada na análise de código é a versão **3.3.10**. No gerenciador de bibliotecas, instale **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library**, **Adafruit BusIO** e **NimBLE-Arduino 2.6.0** de h2zero.
3. Selecione a placa ESP32-C3 correspondente ao módulo e a porta USB. Confira flash, partições e [pinagem](ArquedyMini/Config.h). Use **Verificar** antes de **Carregar**. Em atualizações, preserve o esquema de partições e mantenha a opção de apagar toda a flash desativada.
4. No rosto, toque em **A** para entrar no menu. Use **A** para avançar e **B** para selecionar. Segure **A** por cerca de um segundo para voltar ao rosto.

## Conectar pelo celular

Sem uma rede configurada, abra **Painel** no pet e conecte o telefone à rede temporária **Arquedy-Config**. Use a senha de Wi-Fi exibida na tela. Se a rede já tiver expirado, toque em **B** quando aparecer **Criar rede**.

No navegador, digite `http://` seguido do endereço IP mostrado no display. Digite o código de dez dígitos do painel, diferente da senha da rede. Em **Sistema**, informe a rede de 2,4 GHz. Depois da reinicialização, conecte o telefone à mesma rede e confira o novo IP e o novo código.

O painel usa HTTP local. Use uma rede de confiança e não exponha a porta à internet. Se preferir definir a rede antes da gravação, copie [Private.h.example](ArquedyMini/Private.h.example) para `ArquedyMini/Private.h`. Edite apenas a cópia local. Nunca publique esse arquivo, backups, binários personalizados ou fotos que mostrem códigos de acesso.

## Hardware de referência

| Componente | Ligação ou configuração |
|---|---|
| Controlador | ESP32-C3 |
| Display | TFT ST7735 de 128 × 128 px, SPI, inicialização `INITR_144GREENTAB` |
| TFT CS / DC / RST | GPIO 2 / 0 / 5 |
| TFT MOSI / SCK | GPIO 4 / 3 |
| Botão A / B | GPIO 8 / 10, ativos em nível baixo, pull-up interno |
| LED de aviso | GPIO 11 no modelo de referência. Desative `ARQ_LED` se sua placa for diferente |

A iluminação do modelo de referência está ligada diretamente à alimentação. O modo portátil reduz a frequência de atualização da tela e ativa a economia do Wi-Fi. A autonomia ainda não foi medida.

## Recursos

| Área | O que experimentar |
|---|---|
| Pet | Veja as 28 expressões no menu, faça carinho com B e ajuste o sarcasmo pelo painel. A energia, o afeto e os hábitos influenciam as reações. |
| Jogos | Reflexo, memória, desvio, pedra-papel-tesoura, pesca, equilíbrio, corrida e conta rápida. Há recordes, moedas e metas semanais. |
| Rotina | Pomodoro com pausas automáticas, cronômetro com voltas, temporizador, três alarmes, hidratação e registro de treinos. |
| Dados | Histórico de até 30 dias, dez treinos e backup local. O firmware grava mudanças periódicas a cada dez minutos e antecipa algumas gravações. |
| Painel | Personalize o pet, ajuste o relógio, envie mensagens e consulte a previsão para uma cidade. A consulta do tempo é opcional e usa o navegador. |
| iPhone | O perfil AMS tenta ler a faixa e controlar a música. O HID envia apenas comandos de mídia. Os avisos por categoria dependem do iOS e vêm desativados. |
| Integrações | A [ponte em Python](Companion/arquedy.py) conecta o painel ao Ollama local e, opcionalmente, consulta um endereço HTTPS de status. |

## Se o iPhone encontrar o pet, mas não conectar

Ligue o dispositivo segurando **B** para abrir o teste sem Wi-Fi. Solte o botão e escolha **B** para `Arquedy9` ou **A** para `Arq Som`. Reinicie para trocar de perfil. O indicador `N0 E1` significa que o firmware anunciou o dispositivo, mas não registrou uma conexão. A causa ainda não foi confirmada.

O programa [TesteRadio](TesteRadio/TesteRadio.ino) permite testar uma segunda implementação BLE sem o pet e sem Wi-Fi. **Gravá-lo substitui temporariamente o firmware principal.** Consulte o [roteiro de teste e retorno](LEIA-ME.md) antes de usar.

## Relatar um problema

Abra uma [issue](https://github.com/samuelenguni-beep/arquedy-mini/issues) com o modelo da placa, versão do firmware, versão do pacote ESP32 e o procedimento que reproduz o erro. Para BLE, inclua o perfil, a versão do iOS e os indicadores N, E, U, S e D. Remova senhas, PINs e dados pessoais dos registros e das imagens.
