# Arquedy Mini

**Pet virtual de mesa para ESP32-C3 • Firmware 0.9.3 em testes**

Um rosto animado ocupa o display de 1,44″. Dois botões controlam o pet, os jogos e as ferramentas da rotina. O pet continua funcionando sem internet. Na rede local, o navegador do celular permite ajustar a personalidade, consultar o progresso e exportar um backup.

**API opcional para VPS** · [Instalação no Ubuntu com Docker e configuração no ESP32](api/README.md). Sem `ARQ_API_URL`, as consultas diretas continuam ativas.

**Teste na placa em 14/12/2026** — O responsável pelo projeto confirmou o funcionamento do [firmware 99c96c9](https://github.com/samuelenguni-beep/arquedy-mini/commit/99c96c910cb37a2462319ccd6bccc32f19e57408) com a API hospedada em Ubuntu, Docker Compose e Cloudflare Tunnel. Veja [como reproduzir a instalação](api/README.md#cloudflare-tunnel) e [como testar o resumo](api/README.md#teste-externo).

## Hibernação automática

De domingo a quinta às 23h, o aparelho salva o estado e entra em sono profundo até as 5h da manhã seguinte, no horário de Brasília. Sexta e sábado à noite ficam livres. A regra funciona em Mesa e Portátil. Se o relógio ficar válido durante a madrugada, o aparelho calcula apenas o tempo restante. Sem data válida, continua ligado. Para mudar a agenda, edite a tabela `nights` em `ArquedyMini/Night.h` antes de compilar.

A rotina aguarda um minuto sem interação e respeita jogos em andamento, contadores ativos, alertas, pareamento com PIN e operações de rede em andamento. Um alarme habilitado ou tarefa prevista até as 5h mantém a placa acordada até o atendimento. Com menos de um minuto restante, o aparelho fica acordado. A hibernação manual mantém os tempos anteriores e pode atravessar alertas.

Apagar a tela só desliga a iluminação e reduz o trabalho de desenho. No sono profundo, o programa fica suspenso até o temporizador despertar a placa. O horário pode variar com a precisão do relógio interno e a duração da inicialização.

## Novidades do C3

Antes de atualizar, exporte o progresso em **Painel → Dados** e guarde o seu `Private.h`. Mantenha o esquema de partições e preserve a flash. O firmware lê o backup anterior ARQ9 e exporta ARQ2 com a personalidade. A agenda e os ajustes de tela ficam separados do backup.

**Atalho de brilho** — no rosto, segure B por 3 s e solte para abrir Energia. Segure B por 1 s e solte para abrir Tela. Também dá para entrar por **Menu → Tela**. A avança entre os campos, B altera e A por 1 s volta ao rosto.

| Campo | Opções |
|---|---|
| Brilho | 10 a 100% em passos de 10%. Depois de 100%, volta a 10%. |
| Apagar em | 30, 60, 120 ou 300 segundos |
| Automático | Reduz o brilho à metade na metade do prazo e apaga ao final. Desative para manter o brilho fixo. |

A configuração inicial usa 100%, 300 s e automático ligado. A placa grava as mudanças na memória local. O primeiro aperto com a tela apagada só desperta, mesmo ao segurar ou apertar os dois botões. Solte antes de dar o próximo comando. As contagens continuam. Jogos em andamento e alertas que exigem resposta mantêm a tela acesa. **Hibernar** interrompe o processamento e desliga o GPIO de iluminação até o despertar programado ou reinício.

### Vida e agenda

- Em **Menu → Casa**, A troca de ambiente e B volta ao pet. **Personalidade** mostra a fase, cinco traços e a meta mensal. **Carta** abre a mensagem do dia. B volta ao pet nas duas telas. O asterisco no rosto indica carta nova.
- Em **Painel → Vida**, consulte os traços, as medalhas e o diagnóstico. Configure até quatro regras de reação. O pet aprende com carinhos, vitórias, tarefas e focos. A carta local usa a data sincronizada e o histórico de atividade.
- Em **Painel → Rotina**, cadastre até 12 tarefas com prioridade, dias da semana, aviso prévio e indicação visual. Confira o horário de Brasília. No C3, **Menu → Tarefas** mostra a lista. A avança e B volta ao menu. Quando vencer, A adia 5 minutos e B conclui. O histórico guarda as últimas dez conclusões.
- Para sincronizar com a VPS, use o [serviço compatível do S3](https://github.com/samuelenguni-beep/arquedy-mini-s3/blob/main/VIDA.md) e preencha apenas os pares desejados de URL e token em `Private.h`. O serviço de resumo deste repositório, sozinho, não oferece essas rotas. Agenda envia títulos e horários. Vida envia o identificador do pet e contagens diárias. Mantenha as chaves separadas. Sem essas opções, a agenda, as cartas locais e a personalidade continuam funcionando. No modo Portátil, a sincronização aguarda a conexão.

## Interface

O início mostra a hora e a temperatura externa da cidade configurada. A aba PET mostra o nível e o XP. Toque em A para ver a contagem em FOCO, a meta diária em STATUS ou a opção selecionada em MENU. A meta diária considera os minutos de sessões concluídas. Antes da sincronização, o relógio mostra traços. A temperatura também mostra traços quando a previsão está ausente ou tem 30 minutos ou mais.

![Simulação das quatro abas, clima e modo noturno com dados de exemplo](ArquedyMini/Abas.png)

**Atualização de uma versão anterior**

Extraia a nova versão em outra pasta. Copie apenas o seu `Private.h` anterior para junto do novo `ArquedyMini.ino` e abra esse novo sketch. Confira se existe `Summary.h`. Com a URL configurada, o título da tela deve ser **Clima / API**. A indicação **Clima / direto** identifica as consultas individuais. Se aparecer apenas **Clima**, confira a versão gravada. Veja o [guia de diagnóstico](api/README.md#diagnostico).

![Nove telas simuladas com dados de exemplo](ArquedyMini/Telas.png)

## Controles rápidos

No rosto, **toque A até destacar MENU e confirme com B**. Toque A de novo até chegar à opção desejada e toque **B para abrir**. Para voltar ao rosto, **segure A por 1 segundo e solte**.

Se os botões não têm letras, teste no rosto. O que muda o atalho é **A** (GPIO 8). O que confirma a seleção é **B** (GPIO 10).

| Onde você está | O que fazer | Resultado |
|---|---|---|
| Rosto | A curto | Alterna entre PET, FOCO, STATUS e MENU |
| PET | B curto | Faz carinho |
| FOCO | B curto | Abre a contagem. Outro toque em B inicia ou pausa |
| STATUS | B curto | Mostra a meta diária. A alterna entre produtividade, atributos e perfil |
| MENU | B curto | Abre a lista de funções |
| Rosto | B por 1 s | Abre o relógio |
| Rosto | B por 3 s | Abre Energia |
| Menu | A curto / B curto | Avança / abre a opção destacada |
| Durante o uso normal | A + B juntos por 2 s | Abre a cor dos olhos |
| Alerta de alarme, água ou temporizador | A curto / B curto | Adia 5 minutos / dispensa o aviso |

**Solte o botão para executar o comando individual.** Toque curto dura menos de 0,9 s. Para o comando de 1 s, segure cerca de um segundo e solte antes de 3 s. Para o de 3 s, segure pelo menos três segundos e solte. Alertas e confirmações de pareamento têm prioridade sobre os atalhos.

**Como zerar o cronômetro** — se estiver contando, toque B para pausar. Depois segure B por 3 s e solte. Isso apaga também as voltas.

**Como desligar com segurança** — no rosto, segure B por 3 s e solte. Em Energia, toque A para abrir Hibernar. Dê **um toque curto em B** para abrir Desligar. Confira o título da tela, segure B por 3 s e solte. Só retire a alimentação quando aparecer **SALVO / Pode desligar**.

[Rotina e treino](#rotina-e-treino) · [Bluetooth e música](#bluetooth-e-música) · [Wi-Fi e consultas](#wi-fi-e-consultas) · [Pet e aparência](#pet-e-aparência) · [Energia](#energia) · [Jogos](#jogos)

![Prévia dos 28 estados e expressões do rosto, gerada pelo código de desenho](ArquedyMini/Expressoes.png)

[Guia de instalação e diagnóstico](LEIA-ME.md) · [Controles rápidos](#controles-rápidos) · [Desenvolvimento e testes](DESENVOLVIMENTO.md)

## Guia por tela

### Rotina e treino

As contagens continuam em segundo plano ao voltar ao rosto. Para **pausar**, use B na tela da contagem.

| Tela | A curto | B curto | B segurado e solto |
|---|---|---|---|
| Relógio | Menu | Menu | — |
| Cronômetro | Marca volta enquanto conta. Pausado, abre o menu | Inicia, pausa ou retoma | 3 s com a contagem pausada zera o tempo e apaga as voltas |
| Voltas | Percorre os últimos cinco tempos acumulados | Menu | — |
| Foco | Menu | Inicia ou pausa. Durante a pausa automática, antecipa o próximo foco | 3 s com o foco pausado zera o tempo. Durante a pausa automática, encerra a pausa e zera o ciclo |
| Treino | Registra uma série e reinicia o descanso. A primeira série inicia o treino | Inicia ou pausa o descanso | **1 s encerra e salva o treino ativo**. 3 s com o descanso pausado zera só o descanso |
| Temporizador | Soma 1 min quando zerado | Inicia, pausa ou retoma | 1 s soma 10 min quando zerado. 3 s com a contagem pausada zera |
| Hidratação | Menu | Registra 250 ml | 1 s desfaz um copo |
| Ajustes | Escolhe foco, descanso, meta de água ou lembrete | Altera o valor | 1 s salva e volta ao menu |

Para trocar a duração do foco ou do descanso, primeiro pause e zere a contagem correspondente.

**Configurar um alarme**

1. Em **Alarmes**, toque A para escolher um dos três alarmes.
2. Toque B para editar a hora. Use A para avançar e B para confirmar.
3. Use A para avançar um minuto ou B por 1 s para avançar dez minutos.
4. Toque B para salvar e ativar. Fora da edição, B por 1 s liga ou desliga o alarme selecionado.

### Bluetooth e música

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

| Tela | A curto | B curto | B por 1 s |
|---|---|---|---|
| Música / iOS | Próxima faixa | Reproduz ou pausa | Faixa anterior |
| Volume | Diminui | Aumenta | — |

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

### Wi-Fi e consultas

| Tela | A curto | B curto |
|---|---|---|
| Painel | Menu | Executa a ação exibida na última linha. Pode ligar o Wi-Fi, criar a rede de configuração ou desligar o Wi-Fi |
| Clima | Alterna entre a leitura atual e três previsões | Atualiza a previsão |
| São Paulo FC | Percorre próximos jogos e resultados | Atualiza a lista exibida |
| Notícias | Passa à próxima notícia. O texto muda de página sozinho | Atualiza os destaques |

Em **Painel**, B por 3 s autoriza a atualização de firmware via Wi-Fi por 60 segundos quando a placa tem partição OTA. Se uma consulta estiver em andamento, aguarde e tente novamente. Veja [como conectar o celular](#conectar-pelo-celular).

### Pet e aparência

| Tela | A curto | B curto |
|---|---|---|
| Meu pet, Conquistas, Diário e Expressões | Próxima página ou item | Menu |
| Cor dos olhos e Tamanho | Altera a aparência | Salva e volta ao rosto |
| Acessórios | Próximo item | Compra e equipa, ou equipa se já tiver |
| Coleção | Próximo estilo | Compra se necessário, equipa e volta ao rosto |
| Missões, Semana e Sistema | Menu | Menu |

### Energia

| Tela | A curto | B curto | B por 3 s |
|---|---|---|---|
| Energia | Abre Hibernar | Alterna entre Mesa e Portátil | — |
| Hibernar | Escolhe 30, 60, 120, 240 ou 480 minutos | **Abre Desligar** | **Salva e hiberna** pelo tempo escolhido |
| Desligar | Cancela e volta ao rosto | Sem ação | Salva, confere a gravação e aguarda o corte de energia |

Na hibernação, os botões não acordam a placa e alarmes podem ser perdidos. Aguarde o tempo escolhido ou use reset. Em Desligar, a placa continua alimentada até você cortar a energia. Se aparecer erro de gravação, mantenha o aparelho ligado.

### Jogos

Na seleção, **A** troca de jogo e **B** inicia. No resultado, **A** volta à lista e **B** joga de novo. Para abandonar uma partida e voltar ao rosto, segure A por 1 s e solte.

| Jogo | Como jogar |
|---|---|
| Reflexo | Toque B quando o sinal acender. Antecipar perde a rodada |
| Memória | Aguarde a sequência terminar e repita os toques A e B na mesma ordem |
| Desvio | A escolhe a esquerda e B a direita. Desvie de 12 obstáculos |
| Pedra, papel e tesoura | A muda a escolha e B joga. Ganhe três rodadas |
| Pesca | Toque B quando o marcador estiver na zona verde. Acerte três vezes em 15 s |
| Equilíbrio | A corrige para a esquerda e B para a direita. Aguente 12 s sem sair dos limites |
| Corrida | Comece com A e alterne A e B. Complete 24 toques em menos de 10 s |
| Conta rápida | A se a conta estiver certa, B se estiver errada. Acerte seis contas |

## Novidades da 0.9.2

- **Clima** com previsão e aviso de chuva para a próxima hora. Em modo direto, ajuste a cidade e as coordenadas em Private.h. No modo API, a VPS define a localização.
- **São Paulo FC** com os próximos jogos e últimos resultados. **Notícias** com manchetes e resumos do g1.
- Personalidades mais curtas sem repetição consecutiva. Animações a cada 5 a 20 segundos, raiva temporária e tristeza gradual.
- Inclui os modos Mesa e Portátil, hibernação e desligamento com verificação da gravação da versão 0.9.1. No rosto, segure B por 3 segundos e solte para abrir Energia.

Nas telas online, A avança e B atualiza. Para receber previsões regulares, mantenha o modo Mesa. Consulte [fontes, privacidade, intervalos e testes](LEIA-ME.md). O uso simultâneo de BLE e HTTPS ainda precisa de teste físico.

## Diagnóstico de reinícios no C3

Se o aparelho reiniciar repetidamente, mantenha **B** pressionado desde a partida até aparecer **MODO LOCAL**. Solte B. Um toque em A ou B fecha o aviso. Se soltar antes de três segundos durante a inicialização, continua disponível o atalho para a tela de Bluetooth.

O firmware também tenta iniciar em modo local após panic, watchdog, queda de tensão detectada ou reinício por software inesperado no primeiro minuto. Nesse modo, Wi-Fi e BLE não iniciam automaticamente. Os dados e perfis salvos permanecem na placa. Aguarde um minuto e teste primeiro **Menu → Painel → B** para ligar o Wi-Fi. Depois, teste **Menu → Bluetooth**. Para repetir a partida normal, desligue e ligue sem pressionar os botões.

Fotografe a tela antes de fechar o aviso. A última etapa indica o último ponto registrado, não necessariamente a origem do erro. O registro é volátil e pode desaparecer sem alimentação. O Monitor Serial a 115200 baud mostra as linhas `[C3]` com motivo do reset, tempo, memória livre, maior bloco disponível e margem de pilha da tarefa principal. Se ocorrer nova falha, guarde também as mensagens imediatamente anteriores ao reset.

## Primeira gravação

1. Baixe o projeto em **Code → Download ZIP**, extraia a pasta inteira e abra [ArquedyMini.ino](ArquedyMini/ArquedyMini.ino) no Arduino IDE. Mantenha os arquivos da pasta juntos, inclusive `build_opt.h`. Esse arquivo seleciona GNU C++17 para o sketch e as bibliotecas, inclusive a função `constexpr` da NimBLE. Se a IDE ainda indicar erro em `hexToByte`, confira se abriu o novo sketch e se a placa usa o pacote da Espressif indicado abaixo.
2. No gerenciador de placas, instale **esp32 by Espressif Systems**. A referência usada na análise de código é a versão **3.3.10**. No gerenciador de bibliotecas, instale **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library**, **Adafruit BusIO** e **NimBLE-Arduino 2.6.0** de h2zero.
3. Selecione a placa ESP32-C3 correspondente ao módulo e a porta USB. Confira flash, partições e [pinagem](ArquedyMini/Config.h). Use **Verificar** antes de **Carregar**. Em atualizações, preserve o esquema de partições e mantenha a opção de apagar toda a flash desativada.
4. No rosto, use **A** até destacar **MENU** e confirme com **B**. Use **A** para avançar e **B** para selecionar. Segure **A** por cerca de um segundo para voltar ao rosto.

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
| Luz de fundo | PWM no GPIO 6 |
| LED de aviso | GPIO 11 no modelo de referência. Desative `ARQ_LED` se sua placa for diferente |

O PWM assume nível alto para acender. Se a sua placa funcionar ao contrário, defina `#define ARQ_BACKLIGHT_ACTIVE_LOW 1` no arquivo local `Private.h`. Mesa e Portátil mantêm a economia mínima do modem Wi-Fi para coexistir com o Bluetooth. Em Mesa, o Wi-Fi permanece conectado. Em Portátil, o pet também reduz a frequência de atualização da tela e pode desligar o Wi-Fi após sincronizar o relógio. A autonomia ainda não foi medida.

## Recursos

| Área | O que experimentar |
|---|---|
| Pet | Veja as 28 expressões no menu, faça carinho com B em PET e ajuste o sarcasmo pelo painel. A energia, o afeto e os hábitos influenciam as reações. |
| Jogos | Reflexo, memória, desvio, pedra-papel-tesoura, pesca, equilíbrio, corrida e conta rápida. Há recordes, moedas e metas semanais. |
| Rotina | Pomodoro com pausas automáticas, cronômetro com voltas, temporizador, três alarmes, hidratação e registro de treinos. |
| Dados | Histórico de até 30 dias, dez treinos e backup local. O firmware grava mudanças periódicas a cada dez minutos e antecipa algumas gravações. |
| Painel | Personalize o pet, ajuste o relógio, envie mensagens e consulte a previsão para uma cidade. A consulta do tempo é opcional e usa o navegador. |
| iPhone | O perfil AMS tenta ler a faixa e controlar a música. O HID envia apenas comandos de mídia. Os avisos por categoria dependem do iOS e vêm desativados. |
| Integrações | A [ponte em Python](Companion/arquedy.py) conecta o painel ao Ollama local e, opcionalmente, consulta um endereço HTTPS de status. |

## Se o iPhone encontrar o pet, mas não conectar

Siga o [teste com o perfil ANCS](#bluetooth-e-música) e confira [os códigos de diagnóstico](#como-ler-o-diagnóstico-bluetooth). Se o pareamento funcionar, volte ao modo normal e verifique a reconexão com Wi-Fi.

O programa [TesteRadio](TesteRadio/TesteRadio.ino) permite testar uma segunda implementação BLE sem o pet e sem Wi-Fi. **Gravá-lo substitui temporariamente o firmware principal.** Consulte o [roteiro de teste e retorno](LEIA-ME.md) antes de usar.

## Relatar um problema

Abra uma [issue](https://github.com/samuelenguni-beep/arquedy-mini/issues) com o modelo da placa, versão do firmware, versão do pacote ESP32 e o procedimento que reproduz o erro. Para BLE, inclua o perfil, a versão do iOS e os indicadores de todas as linhas do diagnóstico. Remova senhas, PINs e dados pessoais dos registros e das imagens.
