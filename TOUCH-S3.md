# Arquedy Mini • LCDWIKI ESP32-S3 de 2,8″

Use a versão com FT6336G capacitivo. A seleção do ESP32-S3 ativa este conjunto de pinos automaticamente. O ESP32-C3 continua usando a tela e os botões originais.

## Instalação pelo Arduino IDE

1. Baixe o [ZIP desta versão](https://github.com/samuelenguni-beep/arquedy-mini/archive/refs/heads/esp32s3-touch-28.zip), extraia e abra **ArquedyMini/ArquedyMini.ino**.
2. Instale **esp32 by Espressif Systems 3.3.10**, **NimBLE-Arduino 2.6.0**, **Adafruit GFX Library**, **Adafruit BusIO** e **Adafruit ILI9341**. O áudio usa ESP_I2S do pacote ESP32.
3. Selecione **ESP32S3 Dev Module**, **Huge APP (3MB No OTA)**, **Hardware CDC and JTAG** e o tamanho de flash da placa. Grave por USB. Essa partição não permite atualização OTA.
4. Antes de gravar, configure a rede conforme abaixo.

## Wi-Fi e VPS

Abra a aba **Config.h** na IDE e preencha as aspas de `ARQ_SSID` e `ARQ_PASSWORD` com uma rede de 2,4 GHz. Grave o sketch por USB. O ícone Wi-Fi aparece na barra superior e **Menu → Painel** mostra o IP quando conectado.

Se já tiver o **Private.h** do C3, copie-o para a pasta do sketch antes de abrir a IDE. Nesse caso edite apenas o Private.h, que substitui o bloco de credenciais do Config.h. Também é possível fazer uma cópia de **Private.h.example** com esse nome. Guarde os dados apenas localmente. Não publique o Config.h preenchido nem o binário personalizado.

Com SSID preenchido, o S3 usa a rede definida no código. Com SSID vazio, usa a rede salva no painel ou abre Arquedy-Config se não houver rede salva. Na reconexão de um telefone já pareado, o Bluetooth pode iniciar primeiro.

Para usar a VPS, habilite também `ARQ_API_URL` e `ARQ_API_TOKEN` no mesmo arquivo, com a URL HTTPS completa terminando em `/v1/resumo` e o token sem o prefixo Bearer. Sem essas definições o firmware faz as consultas diretas de clima, futebol e notícias. A temperatura pode mostrar traços até a primeira atualização.

## Controles

O desenho ocupa 240 × 240 pixels. Na faixa de 80 pixels à direita ficam, de cima para baixo, A, B, Início e Cores. Os dois primeiros mostram nomes de ações no rosto, no menu, nas confirmações e nos avisos. Os comandos são executados ao soltar.

| Onde | Gesto | Ação |
|---|---|---|
| Aba PET | Toque no rosto ou em Afeto | Carinho |
| Rosto | Segure o rosto por 1 s / 3 s | Relógio / Energia |
| Tela inicial | Toque em PET, FOCO ou STATUS | Mostra o resumo da aba. Toque no quadro ou em Abrir para entrar em Foco ou Status |
| Tela inicial | Deslize na horizontal ou toque em Abas | Alterna entre as quatro abas |
| Tela inicial | Toque em MENU | Abre a lista |
| Menu | Deslize para cima ou para baixo | Próxima opção ou anterior |
| Menu | Toque em uma das cinco linhas | Abre a opção tocada |
| Jogos e demais telas | Metade esquerda / direita do quadro | A / B, inclusive comandos longos |
| Barra lateral | Início / Cores | Voltar ao rosto / abrir a paleta |
| Energia | Segure B por 1 s e solte antes de 3 s | Ativa ou desativa o brilho automático e salva a preferência |
| Sistema | Observe Mic e fale perto da placa | Mostra o pico local da entrada, sem gravar arquivos nem enviar áudio |
| Inicialização | Mantenha o dedo na segunda área lateral (B) durante a inicialização do touch | Atalho de Bluetooth sem Wi-Fi |

Para as demais funções, use a tabela A/B do [guia principal](README.md). Confirmar e dispensar alertas têm prioridade. A tela Volume controla o iPhone. Os sons locais têm volume fixo.

## Teste na placa

- Na partida, confira as faixas vermelha, verde, azul, branca e preta, nessa ordem. A indicação Touch 0x38 OK confirma comunicação I²C. A leitura direta por Wire dispensa a biblioteca FT6206. Em caso de falha, o firmware tenta novamente a cada cinco segundos.
- Confira a orientação em paisagem. Toque em Menu e abra uma opção acima e outra abaixo da seleção. Teste Início e Cores. Ao mudar a paleta, confira se o LED acompanha os olhos.
- Deixe o aparelho sem toque. Com a opção automática ligada por padrão, o PWM muda de 255 para 128 após 60 s e para zero após 120 s. O LED apaga junto. O primeiro toque com a tela apagada só desperta. Confira se o cronômetro continuou contando. A hibernação manual é separada e usa o tempo escolhido para acordar.
- Confira o som inicial, o carinho e o aviso do temporizador. Em Sistema, observe a variação do microfone. Se faltar som, consulte o monitor serial a 115200 e confirme a polaridade de AUDIO_EN da sua revisão. Foi usada a indicação LOW para tocar e HIGH para silenciar.
- Falha de touch em 0x38 ou falha de áudio em 0x18 aparece no diagnóstico de inicialização. A ausência de áudio não interrompe a interface.

## Ligações usadas

| Componente | GPIO |
|---|---|
| ILI9341 HSPI | SCK 12, MOSI 11, MISO 13, CS 10, DC 46, sem reset dedicado |
| Luz de fundo | 45, PWM ativo alto |
| FT6336G e ES8311 | SDA 16, SCL 15. Touch INT 17 e RST 18 |
| WS2812 | 42, brilho limitado a 60/255 por canal |
| I2S estéreo, 16 bits, 22050 Hz | MCLK 4, BCLK 5, LRCK 7, DOUT 8 e DIN 6 |
| Amplificador 8002E | 1 |

Os testes locais rodam com `python TestesPC/testar.py`. A compilação USB está em [GitHub Actions](https://github.com/samuelenguni-beep/arquedy-mini/actions/workflows/mini-s3.yml). Os testes de software não verificam a orientação real do painel nem os níveis elétricos.
