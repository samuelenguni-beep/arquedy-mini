# Arquedy Mini 0.9.3 | Edição pública

No modo direto, a previsão padrão usa **São Paulo capital**. Para alterar, copie ArquedyMini/Private.h.example para Private.h na mesma pasta. Edite ARQ_CITY com o nome curto em ASCII e ARQ_COORDS com a latitude e longitude decimais da cidade. Mantenha o fuso UTC−3. Use a localização aproximada da cidade. Deixe os campos de Wi-Fi vazios para configurar a rede pelo painel. Nunca publique Private.h nem o binário personalizado.

Para personalizar a saudação do relógio, adicione por exemplo `#define ARQ_USER "Ana"` ao seu `Private.h` local. Use até oito caracteres sem acentos. Sem essa opção, o relógio mostra apenas a saudação.

## Clima, São Paulo FC e notícias

Selecione MENU com A e confirme com B, avance com A e toque B para selecionar uma das três telas no fim da lista. Dentro da tela, A avança, B solicita uma atualização e A por 1 segundo leva de volta ao rosto. A hora precisa estar ajustada para validar os certificados HTTPS. No modo direto, o ESP32 consulta cada fonte separadamente.

No modo **Clima / API**, a VPS mantém as quatro fontes em cache nos intervalos da tabela. O ESP32 busca o resumo a cada 15 minutos e tenta novamente após 5 minutos em caso de falha. B consulta o resumo completo já disponível na VPS. Configure a localização no arquivo local `api/.env` da VPS (código em arquedy-mini-s3). Consulte o [guia da API](https://github.com/samuelenguni-beep/arquedy-mini-s3/blob/main/api/README.md) para configurar a URL e o token no `Private.h` da placa.

| Tela | Conteúdo | Atualização com Wi-Fi ligado |
| --- | --- | --- |
| Clima | Temperatura atual, condição do céu e três previsões horárias com probabilidade e volume de chuva | 15 min |
| São Paulo FC | Até três próximos jogos e três resultados, com mandante à esquerda e horário de Brasília. A alterna os jogos e muda entre as listas | Agenda a cada 6 h e resultados a cada hora |
| Notícias | Quatro destaques recentes do g1 com título e resumo do próprio feed. As páginas de cada notícia avançam a cada 6,2 segundos | 30 min |

O aviso de chuva aparece no rosto quando a próxima hora da previsão indica pelo menos 60% de probabilidade ou 0,2 mm. Há um intervalo mínimo de uma hora entre avisos. Durante o sono fica silencioso. É uma previsão aproximada, sem garantia de chuva. Para acompanhar a chuva durante o dia, use Mesa. No modo Portátil, o Wi-Fi pode ficar desligado por seis horas. A atualização manual com B religa a rede e pede dados novos.

O indicador “Ha 12m” significa que a última leitura tem 12 minutos. Uma falha preserva a leitura anterior em RAM e aparece na tela. Os dados da internet são descartados ao reiniciar. Quando os rádios estão ocupados com pareamento, atualização ou uma consulta, aguarde a conclusão. Em caso de falta de memória, teste a consulta antes de iniciar o Bluetooth. Não é necessário alterar o esquema de partições de uma 0.9.1 que já utilize Minimal SPIFFS de 1,9 MB com OTA.

**Fontes e privacidade**. [Open-Meteo](https://open-meteo.com/en/docs) fornece as previsões, com [atribuição CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Verifique os termos antes do uso comercial. A consulta envia as coordenadas configuradas para a cidade. A [ESPN](https://www.espn.com.br/futebol/time/_/id/2026/sao-paulo) recebe o código do clube e a temporada. O [g1](https://g1.globo.com/rss/g1/) fornece o RSS. Os provedores veem o IP da conexão. Os pedidos não incluem nome, senha, código do painel ou progresso. As fontes de futebol e notícias podem mudar de formato ou ficar indisponíveis.

## Personalidade

A fase sarcástica dura 10 a 30 minutos, a carinhosa de 2 a 8 e a brincalhona de 5 a 15. O sorteio exclui a fase anterior. A transição de um salvamento antigo que exceder o novo limite ocorre no próximo minuto de uso. Sono, foco, música e reações podem ter prioridade. Animações espontâneas começam a cada 5 a 20 segundos. Insistir em carinhos rápidos pode provocar de 1 a 3 minutos de raiva. Com a falta de atividade, o tédio passa a alternar com momentos de tristeza que se tornam mais frequentes até o pet se recuperar. Os registros de progresso mantêm o formato da série 0.9.

## Energia, hibernação e desligamento

Segure B no rosto por 3 segundos e solte para abrir Energia. Em Energia, segure B por 1 segundo para abrir [Tela](README.md#novidades-do-c3). Segure A por 1 segundo e solte para voltar ao rosto.

- **Energia**. B alterna Mesa e Portátil. A abre Hibernar. O modo anterior é preservado. Instalações novas começam em Mesa, com o painel disponível continuamente quando conectado.
- **Hibernar**. A escolhe **Ate reset** (sem despertar programado), 30, 60, 120, 240 ou 480 minutos. Segure B por 3 segundos e solte para salvar e entrar em sono profundo. O despertar é pelo tempo escolhido, reset ou religamento. A e B não acordam o sono profundo nesta montagem. O firmware comanda o repouso do ST7735 e mantém a luz de fundo desligada no GPIO 6. Alarmes nesse intervalo podem ser perdidos.
- **Desligar**. Na tela Hibernar, toque B curto para abrir Desligar. A cancela. Segure B por 3 segundos e solte para confirmar. Corte a energia somente ao ver **SALVO / Pode desligar**. O aparelho aguarda sem avançar o jogo. Use reset ou religue para voltar. Em caso de erro mantenha ligado e tente novamente. A placa não corta fisicamente a alimentação.

Os dois comandos gravam o pet, progresso, histórico e ajustes nos blocos alternados da 0.9.0, conferindo a leitura. A chave adicional resume1 guarda cronômetro, voltas, treino, séries, descanso, foco, pausa, temporizador e lembretes adiados. A retomada confere a integridade e as versões dos blocos. Contadores ativos continuam do ponto salvo. Tempo sem energia não conta. Partidas em curso, rascunhos, conexões e mensagens transitórias não fazem parte da retomada. O backup ARQ2 inclui personalidade. A restauração também aceita ARQ9. Agenda, brilho e resume1 ficam fora do arquivo. A gravação periódica continua a cada 10 minutos quando há alterações e em eventos importantes. Se houver queda antes da confirmação, ainda pode haver perda de alterações recentes.

## Como testar o modo Portátil

1. Abra Painel e confira o IP. Saia da tela e aguarde a sincronização NTP. O Wi-Fi desliga após 60 s da sincronização, respeitando 2 minutos desde o último acesso ao painel. Configuração por ponto de acesso, perguntas pendentes e atualização têm prioridade. Sem sincronização, a rede continua tentando conectar. A reconexão automática ocorre após 6 horas de repouso. Em Painel, B liga antes disso. Sem credenciais iniciais ou rede salva, a edição pública abre a rede de configuração.
2. Abra Bluetooth e conecte o iPhone como antes. O firmware solicita +9 dBm no pareamento e 0 dBm com conexão segura e sinal de pelo menos -63 dBm. Abaixo de -75 dBm volta a pedir +9 dBm. O rádio desliga após 3 minutos sem conexão em Portátil fora da tela Bluetooth. Reabra Bluetooth e selecione o perfil para reativar. Os vínculos são preservados.
3. Deixe no rosto. Após 15 s sem interação a CPU pode baixar de 160 para 80 MHz (também em Mesa). Com a tela apagada, os dois rádios desligados e sem contagem ativa ou alertas, o aparelho usa sono leve por até 45 ms entre atividades, com despertar pelos botões. Nos dois modos a tela envia segmentos de pixels alterados. O primeiro quadro e a operação com pouca RAM usam quadro completo.
4. Registre uma volta e um copo, use Desligar, aguarde a confirmação e religue. Confira os valores e teste Hibernar com o menor intervalo antes de usar por mais tempo. Não conte com alarmes enquanto estiver hibernando.

## Atualizar a placa

1. Extraia todo o ZIP em uma pasta nova. Abra **ArquedyMini/ArquedyMini.ino**. O programa principal é esse. TesteRadio é um segundo programa para isolar falhas.
2. No Arduino IDE, mantenha a placa, o tamanho de flash e a tabela de partições da sua instalação anterior. Deixe **Erase All Flash** desativado. Use o pacote esp32 da Espressif 3.3.10, NimBLE-Arduino 2.6.0, Adafruit GFX, Adafruit BusIO e Adafruit ST7735 and ST7789. Faça Verificar antes de enviar. A gravação substitui o firmware anterior. Se o tamanho exceder o limite, confira as partições e o backup antes de mudar a tabela. O perfil PlatformIO pressupõe uma placa compatível de 4 MB e Huge APP sem OTA.
3. Na primeira inicialização, sem rede salva, o firmware cria a rede temporária **Arquedy-Config**. Para definir uma rede inicial no computador, copie o [modelo de configuração](ArquedyMini/Private.h.example) para `ArquedyMini/Private.h` e edite somente a cópia. A rede salva pelo painel tem prioridade sobre esse arquivo. Não publique o arquivo local ou binários com credenciais. O projeto não configura criptografia de flash.

4. O pet preserva as chaves da 0.4 e da 0.5 e adiciona registros alternados de 620 bytes com CRC. A importação da 0.1 permanece disponível. O progresso comum é salvo a cada 10 minutos com mudanças. Eventos importantes antecipam o salvamento. Os relógios de atividades em andamento não são restaurados ao desligar.

## Abrir o painel no iPhone

Na tela do rosto, selecione MENU com A e confirme com B. Avance com A até **Painel** e confirme com B. Aguarde a conexão. No Safari, na mesma rede local, digite http:// seguido do IP exibido. Digite no painel o código de 10 dígitos do pet. Ele muda ao reiniciar. Use somente em Wi-Fi particular de confiança, pois o servidor usa HTTP local. Não encaminhe portas para a internet.

Se não conectar, em Painel pressione B quando aparecer **Criar rede**. Conecte o telefone à rede Arquedy-Config usando o código WiFi mostrado no display. O outro código é para entrar no painel. Use o IP mostrado, abra Sistema e informe uma nova rede de 2,4 GHz. O ponto de acesso dura dez minutos. Se já estiver conectado, B desliga o Wi-Fi e outro toque o religa. Os dois códigos não fazem parte do backup.

- **Hoje** mostra o pet e permite enviar texto. A previsão usa a conexão do navegador e as coordenadas aproximadas informadas no painel. Ao tocar no botão, o navegador consulta o Open-Meteo e envia o resumo ao display. O pet não consulta o provedor sozinho.
- **Pet** ajusta nome, tamanho, cor, sarcasmo, sono, modo portátil e avisos do iPhone. O TFT usa uma fonte ASCII. Prefira mensagens sem acentos.
- **Rotina** permite personalizar três alarmes, metas, ciclos de foco, hidratação e calendário. O ajuste manual de data/hora funciona também pela rede do pet, em UTC−3. NTP pode corrigir a hora depois. Uma data futura incorreta afeta a sequência e as missões.
- **Dados** mostra os últimos 30 dias com atividade registrada e dez treinos encerrados. Baixe uma cópia .arq antes de restaurar. A restauração confere a estrutura e CRC, substitui os registros e reinicia. Use apenas cópias próprias da 0.9. A restauração grava blocos separados. Não desligue durante a escrita.
- **Sistema** exibe memória, conexão e firmware. Para OTA é necessária uma segunda partição de aplicativo compatível. Autorize segurando B por 3 s em Painel e envie em até 60 s apenas o .ino.bin de aplicação exportado da mesma placa. Use USB quando não houver partição. Não há assinatura digital da imagem. Use somente firmware compilado por você e alimentação estável.

## Bluetooth e música

**Teste recomendado para iPhone que encontra o pet, mas dá tempo esgotado**

1. Ligue o pet segurando **B**. Quando aparecer **Teste sem WiFi**, solte B. Esse teste não apaga a rede e ignora a seleção automática.
2. Na tela de perfis, pressione **B de novo por 1 segundo e solte antes de 3**. Procure **Arq Avisos** em **Ajustes → Bluetooth** no iPhone. O iOS pode reapresentar o nome salvo para o mesmo rádio.
3. Se o pet pedir comparação, confira os dois números. B aceita e A recusa. Se pedir digitação, use o número mostrado no pet. Ao retomar um vínculo válido, o código pode não aparecer.
4. Depois de conectar, reinicie sem segurar botões para testar o Wi-Fi junto com o Bluetooth. Em caso de falha, anote todas as linhas do diagnóstico, sem compartilhar PINs. Compare também com B curto na seleção de perfis.

| Na seleção de perfis | Nome anunciado | Uso |
|---|---|---|
| B curto | Arquedy9 | Controle de música e informações da faixa via AMS |
| B por 1 s | Arq Avisos | Teste ANCS com pedido de segurança ao conectar e tentativa de usar AMS |
| A curto | Arq Som | Teclas de mídia HID, sem dados da faixa |

No uso normal, abra **Bluetooth** no menu. Quando já estiver anunciando, A volta ao menu e B abre Música. **Sem conexão, B por 1 s retorna à seleção de perfis.** Para trocar com o telefone conectado, use o teste ao ligar. Os perfis compartilham o mesmo rádio. A opção de avisos do iPhone continua desligada por padrão. Ative-a em **Painel → Pet** para testar a assinatura de notificações e autorize no iPhone se solicitado.

**Reconexão** — o firmware prepara o BLE antes do Wi-Fi. Se houver vínculos, anuncia o último perfil autenticado. Vínculos de versões antigas usam AMS quando ainda não há perfil salvo. O iPhone decide se reconecta. O Wi-Fi espera 8 s quando não há conexão ou aguarda a autenticação e pelo menos 6 s de conexão. Sem vínculos, escolha o perfil no menu. As consultas HTTPS têm uma pausa durante o pareamento e na tela Bluetooth. Uma operação de rede em andamento pode levar alguns segundos para sair. No modo Portátil, o BLE desliga após 3 minutos sem conexão fora da tela Bluetooth.

**Apagar vínculos** — na tela de diagnóstico Bluetooth, B por 3 s abre uma confirmação. B curto apaga todos os pares do pet e A cancela. Esse procedimento é opcional. Não apaga o progresso nem a rede Wi-Fi.

### Como ler o diagnóstico Bluetooth

| Indicador | Significado |
|---|---|
| N / E / U | Conexões entregues ao aplicativo, etapa atual e etapa antes da última desconexão |
| G / F | Eventos de conexão GAP observados e último erro de conexão diferente de zero. G−1 indica que não foi possível registrar o monitor |
| C | Status da última mudança de criptografia. −1 significa que não foi observada e 0 indica sucesso nesse evento |
| S / D | Retorno da solicitação de segurança e motivo de desconexão ou erro interno. S0 sozinho não confirma pareamento |
| A / R / X | Anúncio ativo (1 ou 0), partidas de anúncio feitas pelo firmware e último motivo de término informado pelo rádio |
| T | 1 indica que o pet conseguiu assinar os avisos ANCS. T0 é esperado quando os avisos estão desativados |

**N0 G0 A1** significa que o pet está anunciando sem ter observado um evento de conexão. Não prova que o iPhone não tentou. **N0 G1 F62**, por exemplo, mostra um evento de falha antes de o aplicativo receber a conexão. F pode permanecer com um erro anterior depois de uma nova tentativa. E6 indica autenticação, E7 busca de música, E8 música pronta e E10 controle HID pronto. Os indicadores são reiniciados na abertura de um novo perfil.

### Teste independente opcional

Para testar uma implementação diferente, abra **TesteRadio/TesteRadio.ino**, grave com a mesma tabela, sem apagar a flash, procure MiniTeste e digite o código se solicitado. Esse sketch usa a biblioteca BLE do pacote Espressif e um controle de play/pause, sem Wi-Fi, pet ou NimBLE-Arduino externo. Ele substitui temporariamente o programa principal. Depois, envie novamente ArquedyMini.ino. Não é necessário rodar o teste isolado para usar o restante do projeto.

No teste independente, N conta conexões, E1 indica anúncio, E2 conexão, E3 código, E4 autenticação e E5 desconexão. D informa erro quando disponível. No principal, U é a etapa anterior à desconexão, S o retorno do pedido de segurança e D o motivo de desconexão. E6 indica autenticação, E7 busca do AMS, E8 música pronta e E10 HID pronto.

A tela Música controla faixas e exibe progresso quando o iOS fornece os dados. Volume usa A para diminuir e B para aumentar. HID é só controle. AMS tenta ler a hora do telefone se ainda não houver hora válida. Se ativados no painel e autorizados pelo iOS, os avisos ANCS indicam chamada recebida, chamada perdida ou aviso genérico, sem ler nome, número nem conteúdo da mensagem. A aproximação é estimada pela intensidade do sinal. O Bluetooth permanece experimental.

## Botões e novidades

A avança, B confirma, A por 1 s volta ao rosto e ambos por 2 s abrem cores. O controle considera o momento de soltar. Na tela principal, A alterna entre PET, FOCO, STATUS e MENU. Com PET selecionado, B faz carinho.

- **Jogos** traz Reflexo, Memória, Desvio, Pedra/Papel/Tesoura, Pesca, Equilíbrio, Corrida e Conta Rápida. A seleciona e B inicia. Siga a dica no display. Em Desvio escolha a pista livre. Em Pesca solte B na zona verde três vezes. Em Corrida alterne A e B. Na conta, A significa sim e B não. A tela final permite A para escolher outro e B para repetir. As oito primeiras vitórias diárias dão 10 XP e 2 moedas cada. Recordes de pontuação são maiores quando o resultado é melhor.
- **Semana** concede 10 moedas ao atingir 12 pontos. Uma vitória vale um e um foco concluído vale dois. Quatro novos selos acompanham primeira vitória, 25 vitórias, meta de foco e coleção completa. A virada usa data válida. **Coleção** vende bigode, tiara e diamante. Há detalhes visuais progressivos até o nível 50.
- **Personalidade** combina 72 frases-base com três finais, totalizando 216 variações. O pet observa os períodos de interação em faixas de quatro horas. As fases ponderam afinidade, atividades e preferência de sarcasmo. Datas especiais incluem Natal, Ano-Novo e 1º de abril.
- **Treino** começa com a primeira série em A. B curto controla o descanso. Segure B por 1 s e solte antes de 3 s para encerrar e registrar a sessão. O histórico não identifica exercícios nem carga. **Foco automático** alterna ciclos com pausas de 5 minutos, ou 15 após quatro ciclos. Durante a pausa, B pula e B por 3 s interrompe a sequência.
- **Energia**. Nos dois modos, o modem Wi-Fi usa a economia máxima (dorme entre os beacons do roteador), porque o Bluetooth está desligado nesta compilação; com `ARQ_BLE 1` volta a economia mínima. Nos dois modos a CPU cai para 80 MHz no rosto após 15 s sem interação, e o controlador da tela entra em repouso quando a luz apaga. Com `ARQ_SSID2` e `ARQ_PASSWORD2` no Private.h, se a rede atual não conectar em 15 s o Mini tenta a outra, alternando; a rede salva pelo painel vem primeiro. Em modo portátil, a tela do rosto passa de 20 para 10 quadros/s e o Wi-Fi pode ser desligado após a sincronização. Durante o sono são 5 quadros/s. A luz de fundo usa PWM no GPIO 6. A detecção de USB e bateria depende de confirmação do circuito. O LED do GPIO 11 indica conclusões de foco e descanso. Desative o automático em Tela para manter o visor aceso.
- **Sistema** mostra RAM livre, o pior caso de RAM durante HTTPS desde que ligou (livre / maior bloco), RSSI do Bluetooth e as entradas livres e usadas da NVS, com o estado do armazenamento. ArquedyMini/README.md detalha as demais funções.

## Ponte opcional para IA e status

No computador da mesma rede, inicie o Ollama com um modelo local já instalado. Use Python 3.10 ou mais recente. Substitua o IP e o nome do modelo no exemplo.

```
python Companion/arquedy.py 192.168.1.50 --modelo nome-do-modelo
```

Digite o código atual do painel no terminal e use Perguntar no Safari. A ponte consulta uma pergunta por vez e envia até 80 caracteres para o display. A pergunta fica em RAM por até dois minutos aguardando a ponte. Use Ctrl+C para encerrar. A ponte não inicia sozinha. Opcionalmente acrescente --status com a URL HTTPS de um endpoint seu que aceite HEAD para consultar o estado HTTP a cada cinco minutos. A ponte não instala serviços em VPS nem lê credenciais em servidores. Não foram implantadas integrações específicas com outros aplicativos.

## Validação e testes

Na versão 0.9.3, a suíte também simula falhas e sucessos GAP, criptografia, reanúncio, escolha do perfil salvo e os intervalos de proteção do rádio. Esses testes não reproduzem uma conexão física com o iPhone.

Para executar os testes de computador, use Python 3 e um terminal com MSVC ou g++ disponível. Rode `python TestesPC/testar.py` na pasta principal. A suíte usa uma cópia temporária sem credenciais. Testa os controles, falhas de gravação e recuperação, atualização parcial do display, rede simulada, previsão, chuva, notícias, futebol, virada de data, animações e 10 mil mudanças de fase. Os leitores também foram exercitados no computador com respostas reais das fontes. A estabilidade do Wi-Fi junto com BLE, o consumo, a iluminação, os alarmes e a atualização OTA precisam de validação na placa.
