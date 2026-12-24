# Arquedy Mini

## Arquedy Fit

Nesta versão o Bluetooth está desligado no C3. Os lugares de Bluetooth e Música no menu agora são **Ritmo** (painel) e **Treino Ritmo** (ficha). **Treino** continua funcionando sem conta. O Wi-Fi e o painel local continuam disponíveis.

[Instalação na VPS, vínculo e testes de aceitação](FIT.md)

1. No Mini, abra **Ritmo** e aperte B. No Ritmo, abra **Perfil → Arquedy Mini**, informe o código de seis dígitos em até cinco minutos e aguarde a primeira atualização.
2. Inicie uma sessão no Ritmo com internet. No Mini, abra **Treino Ritmo** e confira o primeiro exercício antes de sair do Wi-Fi.
3. Confira os valores antes de pressionar A. Ao voltar, pressione B no painel **Ritmo**, aguarde **Fila 0** e confira o celular antes de concluir a sessão no Ritmo.

| Tela | A | B | B por 1 s |
| --- | --- | --- | --- |
| Ritmo | Próxima página | Atualizar, gerar código ou tentar a fila parada de novo (B por 3 s descarta o primeiro evento dela) | — |
| Treino Ritmo | Confirmar série ou cardio exibido | Escolher outro exercício; no descanso, pausar ou retomar (B por 3 s abre a lista também no descanso) | Editar quantidade, depois carga, depois voltar |
| Lista de exercícios | Próximo (A por 1 s volta sem trocar) | Fazer este agora | — |
| Editando | Diminuir | Aumentar | Avançar campo |
| Hidratação | Menu | +250 ml | Desfazer último copo do Mini no dia |

**Aparelho ocupado** · Em Treino Ritmo, toque B e escolha outro exercício. O pulado continua na lista e volta a ser o próximo quando você terminar o escolhido, ou antes, se você o escolher de novo. Com um só exercício em aberto, B sincroniza.

**Tela** · Com o Mini vinculado, Ritmo e Treino Ritmo apagam a tela após 30 s sem uso, também no descanso e qualquer que seja o ajuste em **Tela**. No fim do descanso ela acende sozinha com o brilho escolhido. O primeiro toque com a tela apagada só acende. As outras telas seguem o seu ajuste.

**Falha** · No Ritmo, a série de força enviada pelo Mini entra como feita até a falha. Se sobraram repetições, corrija em **Ainda faria**, na série concluída.

Em Ritmo e Treino Ritmo, A+B por dois segundos registra água. Segure A por um segundo para voltar ao rosto. O painel alterna automaticamente em modo Mesa. O painel Ritmo usa o total histórico de treinos finalizados com pelo menos um registro feito. O nível vai de 1 a 100, com uma subida a cada dois ou três treinos, até atingir 100 aos 200 treinos. A faixa aparece no nível 10, os braços no 20, os halteres no 40, a medalha no 50 e a coroa no 100. A idade e o nível Fit continuam ligados ao número de treinos. As atividades também rendem XP para o nível geral do pet.

### XP do Ritmo

| Atividade | XP |
| --- | ---: |
| Série de força feita | 1 |
| Exercício com todos os registros feitos, inclusive cardio | 5 |
| Treino encerrado com algum registro feito | 20 |
| Nova maior carga por exercício e referência no treino, acima de uma marca anterior | 15 |
| Meta de água alcançada no dia | 10 |
| Meta de treinos da semana, a partir de segunda-feira | 50 |

O primeiro sync com a API atualizada inclui o histórico disponível, usando as metas configuradas no Ritmo para avaliar dias e semanas passados. Oito exercícios de força com quatro séries cada e o treino encerrado rendem 92 XP antes de bônus. Cardio não conta como série de força.

O Mini pede o total acumulado depois de enviar a fila. Uma atividade salva pelo celular também conta. Se estiver offline, aguarde Fila 0 antes de encerrar a sessão e sincronize novamente após finalizar para receber os bônus. A tela exibe o acréscimo e a aba PET mostra o XP geral. Cada recompensa observada fica registrada no servidor. Desfazer uma marcação não remove o XP nem permite ganhar de novo pela mesma chave.

Atualize o Ritmo e o firmware. A API antiga mantém a ficha, mas não envia XP. O novo firmware lê registros v4 e v5 e grava em v6 o pet, o saldo já recebido e o início da nova vida. Versões antigas não leem esse novo formato, então evite voltar ao firmware antigo depois da migração.

### Renascer

1. Se o Mini estiver vinculado, sincronize até aparecer **Fila 0** e finalize o treino aberto no Ritmo. Deixe o Wi-Fi disponível.
2. Abra **Menu → Renascer** com B. A instalação do firmware não reinicia o personagem.
3. Segure A e B juntos por 5 segundos, até completar a barra. Soltar antes interrompe a contagem. Um toque separado em A ou B cancela.
4. Aguarde **Renasci! Nivel 1**. Com vínculo, o Mini espera até 30 segundos por uma consulta nova com XP. Sem resposta válida, com fila pendente ou treino em aberto, o progresso fica como estava.

O pet volta a bebê, com 1 ano virtual, nível 1, zero XP, moedas, missões e conquistas. O diário do personagem, a sequência e os contadores pessoais começam de novo. Os acessórios comprados continuam disponíveis, sem nenhum equipado. Para recuperar os selos de coleção, equipe os itens novamente. O nome, as preferências, o Wi-Fi, o vínculo, o histórico do aplicativo e os registros locais de treino são preservados.

O Mini guarda o XP acumulado e a quantidade de treinos informados pelo Ritmo como ponto de partida. Só aumentos a partir desses saldos contam. O painel semanal e a água continuam mostrando os valores reais do aplicativo. Se apagar treinos antigos no Ritmo, a contagem de progresso pode cair até serem registrados novos treinos. Sem vínculo, o renascimento é local e a primeira sincronização futura define o saldo inicial.

### Idade virtual e rosto

Com o Ritmo vinculado, a aba PET mostra o nível Fit e a idade virtual acima do nível de XP. O asterisco indica carta nova. O perfil mostra a fase. A idade acompanha o histórico da ficha sincronizada, inclusive offline, e não avança por tempo de uso. Antes de usar Renascer, desvincular restaura o rosto clássico e vincular outra conta usa o histórico dela. Depois de renascer, vincular uma conta diferente inicia uma nova contagem Fit pelo saldo dessa conta.

| Nível Fit | Idade ao entrar | Fase | Traço do rosto |
| --- | --- | --- | --- |
| 1 | 1 ano | Bebê | Antena enrolada e bochechas |
| 10 | 6 anos | Criança | Faixa vermelha |
| 25 | 15 anos | Adolescente | Fones roxos e sorriso de canto |
| 50 | 30 anos | Adulto | Faixa verde com medalha |
| 75 | 50 anos | Veterano | Têmporas prateadas e óculos |
| 100 | 80 anos | Mestre | Barba e coroa |

Entre os marcos, a idade aumenta gradualmente. As falas espontâneas podem variar conforme a fase. Permanecem as emoções, as preferências de personalidade e os acessórios comprados. No Mestre, laço ou coroa da loja têm prioridade sobre a coroa automática.

**Cardio no Treino Ritmo** · Confira a duração em minutos. Para ajustar, segure B por 1 s, use A para diminuir ou B para aumentar (1 a 300 min) e segure B por 1 s para sair do ajuste. Toque A para registrar o tempo. É a duração informada, sem cronômetro automático. O Mini envia os minutos na mesma fila das séries e passa ao próximo exercício sem descanso após o cardio. Aguarde Fila 0 antes de finalizar no celular.

**Jogos novos** · Em Par ou ímpar, A escolhe par e B escolhe ímpar. Em Maior número, escolha o lado do maior valor com A ou B. Acerte oito rodadas de três segundos. Os jogos usam as recompensas locais existentes sem mudar o formato dos recordes dos oito jogos anteriores.

**Pet virtual de mesa para ESP32-C3 • Firmware 0.9.3 em testes**

Um rosto animado ocupa o display de 1,44″. Dois botões controlam o pet, os jogos e as ferramentas da rotina. O pet continua funcionando sem internet. Na rede local, o navegador do celular permite ajustar a personalidade, consultar o progresso e exportar um backup.

**API opcional para VPS** · [Instalação no Ubuntu com Docker e configuração no ESP32](https://github.com/samuelenguni-beep/arquedy-mini-s3/blob/main/api/README.md), no repositório arquedy-mini-s3 (a API em produção fica lá). Sem `ARQ_API_URL`, as consultas diretas continuam ativas.

**Teste na placa em 14/12/2026** — O responsável pelo projeto confirmou o funcionamento do [firmware 99c96c9](https://github.com/samuelenguni-beep/arquedy-mini/commit/99c96c910cb37a2462319ccd6bccc32f19e57408) com a API hospedada em Ubuntu, Docker Compose e Cloudflare Tunnel. Veja [como reproduzir a instalação](https://github.com/samuelenguni-beep/arquedy-mini-s3/blob/main/api/README.md#cloudflare-tunnel) e [como testar o resumo](https://github.com/samuelenguni-beep/arquedy-mini-s3/blob/main/api/README.md#teste-externo).

## Hibernação automática

Todos os dias às 23h, o aparelho salva o estado e entra em sono profundo até as 5h da manhã seguinte, no horário de Brasília. A regra funciona em Mesa e Portátil. Se o relógio ficar válido durante a madrugada, o aparelho calcula apenas o tempo restante. Sem data válida, continua ligado. Para mudar a agenda, edite a tabela `nights` em `ArquedyMini/Night.h` antes de compilar.

A rotina aguarda um minuto sem interação e respeita jogos em andamento, contadores ativos, alertas, pareamento com PIN e operações de rede em andamento. No Arquedy Fit, espera o descanso, o código de vínculo, dez minutos depois da última ação no Treino Ritmo e o envio da fila enquanto houver Wi-Fi. Um alarme habilitado ou tarefa prevista até as 5h mantém a placa acordada até o atendimento. Com menos de um minuto restante, o aparelho fica acordado. A hibernação manual mantém os tempos anteriores e pode atravessar alertas.

Apagar a tela só desliga a iluminação e reduz o trabalho de desenho. No sono profundo, o programa fica suspenso até o temporizador despertar a placa. O horário pode variar com a precisão do relógio interno e a duração da inicialização.

## Novidades do C3

Antes de atualizar, exporte o progresso em **Painel → Dados** e guarde o seu `Private.h`. Mantenha o esquema de partições e preserve a flash. O firmware lê o backup anterior ARQ9 e exporta ARQ2 com a personalidade. A agenda e os ajustes de tela ficam separados do backup.

**Atalho de brilho** — no rosto, segure B por 3 s e solte para abrir Energia. Segure B por 1 s e solte para abrir Tela. Também dá para entrar por **Menu → Tela**. A avança entre os campos, B altera e A por 1 s volta ao rosto.

| Campo | Opções |
|---|---|
| Brilho | 10 a 100% em passos de 10%. Depois de 100%, volta a 10%. |
| Apagar em | 30, 60, 120 ou 300 segundos |
| Automático | 8 s antes do prazo o brilho desce suavemente até cerca de 25% em 5 s e apaga nos 3 s seguintes. Ao acordar, sobe de 0 ao brilho escolhido em 10 s (um botão no meio da descida volta a subir dali). Desative para manter o brilho fixo. |

A configuração inicial usa 100%, 300 s e automático ligado. A placa grava as mudanças na memória local. O primeiro aperto com a tela apagada só desperta, mesmo ao segurar ou apertar os dois botões. Solte antes de dar o próximo comando. As contagens continuam. Jogos em andamento e alertas que exigem resposta mantêm a tela acesa. **Hibernar** interrompe o processamento e desliga o GPIO de iluminação até o despertar programado ou reinício.

### Vida e agenda

- Em **Menu → Casa**, A troca de ambiente e B volta ao pet. **Personalidade** mostra a fase, cinco traços e a meta mensal. **Carta** abre a mensagem do dia. B volta ao pet nas duas telas. O asterisco no rosto indica carta nova.
- Em **Painel → Vida**, consulte os traços, as medalhas e o diagnóstico. Configure até quatro regras de reação. O pet aprende com carinhos, vitórias, tarefas e focos. A carta local usa a data sincronizada e o histórico de atividade.
- Em **Painel → Rotina**, cadastre até 12 tarefas com prioridade, dias da semana, aviso prévio e indicação visual. Confira o horário de Brasília. No C3, **Menu → Tarefas** mostra a lista. A avança e B volta ao menu. Quando vencer, A adia 5 minutos e B conclui. O histórico guarda as últimas dez conclusões.
- Para sincronizar com a VPS, use o [serviço compatível do S3](https://github.com/samuelenguni-beep/arquedy-mini-s3/blob/main/VIDA.md) e preencha apenas os pares desejados de URL e token em `Private.h`. O serviço de resumo deste repositório, sozinho, não oferece essas rotas. Agenda envia títulos e horários. Vida envia o identificador do pet e contagens diárias. Mantenha as chaves separadas. Sem essas opções, a agenda, as cartas locais e a personalidade continuam funcionando. No modo Portátil, a sincronização aguarda a conexão.

## Interface

O início mostra a hora e a temperatura externa da cidade configurada. A aba PET mostra o nível e o XP. Toque em A para ver a contagem em FOCO, a experiência do pet em STATUS ou a opção selecionada em MENU. A meta diária de minutos continua em FOCO. Em STATUS, a barra mostra o progresso dentro do nível atual. Cada 100 XP completam um nível geral do pet, separado do nível Fit. Antes da sincronização, o relógio mostra traços. A temperatura também mostra traços quando a previsão está ausente ou tem 30 minutos ou mais.

![Simulação das quatro abas, clima e modo noturno com dados de exemplo](ArquedyMini/Abas.png)

**Atualização de uma versão anterior**

Extraia a nova versão em outra pasta. Copie apenas o seu `Private.h` anterior para junto do novo `ArquedyMini.ino` e abra esse novo sketch. Confira se existe `Summary.h`. Com a URL configurada, o título da tela deve ser **Clima / API**. A indicação **Clima / direto** identifica as consultas individuais. Se aparecer apenas **Clima**, confira a versão gravada. Veja o [guia de diagnóstico](https://github.com/samuelenguni-beep/arquedy-mini-s3/blob/main/api/README.md#diagnóstico).

![Nove telas simuladas com dados de exemplo](ArquedyMini/Telas.png)

## Controles rápidos

No rosto, **toque A até destacar MENU e confirme com B**. Toque A de novo até chegar à opção desejada e toque **B para abrir**. Para voltar ao rosto, **segure A por 1 segundo e solte**.

Se os botões não têm letras, teste no rosto. O que muda o atalho é **A** (GPIO 8). O que confirma a seleção é **B** (GPIO 10).

| Onde você está | O que fazer | Resultado |
|---|---|---|
| Rosto | A curto | Alterna entre PET, FOCO, STATUS e MENU |
| PET | B curto | Faz carinho |
| FOCO | B curto | Abre a contagem. Outro toque em B inicia ou pausa |
| STATUS | B curto | Mostra o XP total e quanto falta para subir de nível. A alterna entre experiência, atributos e perfil |
| MENU | B curto | Abre a lista de funções |
| Rosto | B por 1 s | Abre o relógio |
| Rosto | B por 3 s | Abre Energia |
| Menu | A curto / B curto | Avança / abre a opção destacada |
| Durante o uso normal | A + B juntos por 2 s | Abre a cor dos olhos |
| Alerta de alarme, água ou temporizador | A curto / B curto | Adia 5 minutos / dispensa o aviso |

**Solte o botão para executar o comando individual.** Toque curto dura menos de 0,9 s. Para o comando de 1 s, segure cerca de um segundo e solte antes de 3 s. Para o de 3 s, segure pelo menos três segundos e solte. Alertas e confirmações de pareamento têm prioridade sobre os atalhos.

**Como zerar o cronômetro** — se estiver contando, toque B para pausar. Depois segure B por 3 s e solte. Isso apaga também as voltas.

**Como desligar com segurança** — no rosto, segure B por 3 s e solte. Em Energia, toque A para abrir Hibernar. Dê **um toque curto em B** para abrir Desligar. Confira o título da tela, segure B por 3 s e solte. Só retire a alimentação quando aparecer **SALVO / Pode desligar**.

[Rotina e treino](#rotina-e-treino) · [Ritmo](#arquedy-fit) · [Wi-Fi e consultas](#wi-fi-e-consultas) · [Pet e aparência](#pet-e-aparência) · [Energia](#energia) · [Jogos](#jogos)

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
| Energia | Abre Hibernar | Troca o modo: Mesa → Portátil → Automático → Mesa | — |
| Hibernar | Escolhe até o reset, 30, 60, 120, 240 ou 480 minutos | **Abre Desligar** | **Salva e hiberna** até o reset ou pelo tempo escolhido |
| Desligar | Cancela e volta ao rosto | Sem ação | Salva, confere a gravação e aguarda o corte de energia |

Na hibernação, os botões não acordam a placa e alarmes podem ser perdidos. Aguarde o tempo escolhido ou use reset. **Ate reset** é a primeira opção: a placa não liga nenhum temporizador e só volta com o botão de reset ou religando a energia; alarmes, tarefas e a rotina das 23h às 5h não a acordam. Em Desligar, a placa continua alimentada até você cortar a energia. Se aparecer erro de gravação, mantenha o aparelho ligado.

**Bateria** — a placa SpotPear C3-1.44 liga a bateria ao GPIO 1 por um divisor de tensão (cerca de metade da tensão da célula). O Mini lê a cada 2 s e faz a média de uns 30 s, porque o Wi-Fi derruba a tensão por instantes quando transmite.

- **No rosto:** ícone de bateria ao lado do relógio. Ciano cheio = na tomada; branco = bateria; dourado = fraca (abaixo de ~3,6 V, cerca de 15%); rosa = acabando. Com a bateria fraca o pet fica com sono e aparece o aviso "Bateria fraca" a cada 30 min.
- **Menu → Sistema:** tensão, carga aproximada e, depois de 30 min só na bateria, a autonomia estimada em horas até o nível crítico. O diagnóstico do painel web também mostra a bateria.
- **Modo Automático:** Mesa na tomada e Portátil só na bateria. A placa não avisa se o USB está ligado; o Mini deduz pela tensão (perto de 4,2 V ou subindo = tomada; caindo ou abaixo de 4,0 V = bateria). Ao tirar o cabo com a bateria cheia a troca pode levar alguns minutos.
- **Proteção:** abaixo de ~3,45 V o Mini grava tudo e hiberna por 30 min, antes que a queda de tensão o reinicie no meio de uma gravação. Ao acordar, se ainda estiver baixa, hiberna de novo; ligue na tomada para voltar. Nos primeiros 2 min após ligar ele espera, para não hibernar enquanto o carregador começa a carregar uma célula vazia (abaixo de 3,3 V age na hora). A atualização pelo painel (OTA) fica bloqueada com a bateria fraca.
- **Sem bateria no conector:** leitura muito baixa ou saltando (o carregador liga e desliga) conta como tomada, sem aviso nem hibernação.
- **Calibrar:** meça a bateria com um multímetro e compare com Sistema. Se diferir, defina `ARQ_BATTERY_DIVISOR` em `Private.h` (tensão da bateria ÷ tensão do pino; o padrão é 2.0). `ARQ_BATTERY 0` desliga tudo isso. A carga em % é aproximada, pela tensão.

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
| Integrações | A [ponte em Python](Companion/arquedy.py) conecta o painel ao Ollama local e, opcionalmente, consulta um endereço HTTPS de status. |

## Relatar um problema

Abra uma [issue](https://github.com/samuelenguni-beep/arquedy-mini/issues) com o modelo da placa, versão do firmware, versão do pacote ESP32 e o procedimento que reproduz o erro. Para BLE, inclua o perfil, a versão do iOS e os indicadores de todas as linhas do diagnóstico. Remova senhas, PINs e dados pessoais dos registros e das imagens.
