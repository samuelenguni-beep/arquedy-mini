# Arquedy Mini 0.9.3

Consulte LEIA-ME.md na raiz do pacote para instalar, testar o Bluetooth e abrir o painel. Os tempos de 1 s devem ser soltos antes dos 3 s.

## Funções e controles

No rosto, A alterna PET, FOCO, STATUS e MENU. Em PET, B faz carinho. Nos demais atalhos, B abre a tela. No menu, A curto avança, B seleciona, A por 1 s volta ao rosto. Ambos por 2 s abrem cores. O toque individual é reconhecido ao soltar. Os tempos funcionam em segundo plano. A tela dos olhos continua sem indicador de bateria.

| Tela | Uso |
|---|---|
| Música | A próxima, B reproduzir/pausar, B por 1 s anterior. No perfil AMS, título e artista dependem do iPhone e do aplicativo |
| Relógio | Data e hora por NTP, UTC−3. Use uma rede de 2,4 GHz ou o Acesso Pessoal compatível do iPhone |
| Cronômetro | B iniciar/pausar, A correndo registra uma volta, B por 3 s pausado zera e apaga as voltas |
| Voltas | A percorre os últimos cinco tempos acumulados, do recente ao antigo. B retorna ao menu |
| Foco | B iniciar/pausar. B por 3 s pausado zera. Cada ciclo completo dá XP |
| Treino | A soma série e reinicia descanso. B iniciar/pausar. B por 3 s pausado zera o descanso |
| Temporizador | Zerado, A soma 1 minuto e B por 1 s soma 10. De 1 a 120, volta ao início. B iniciar/pausar. B por 3 s pausado zera |
| Hidratação | B registra 250 ml, B por 1 s desfaz um copo. A retorna ao menu |
| Alarmes | A alterna entre três horários. B edita, A incrementa e B confirma hora e depois minuto. B por 1 s soma 10 ao editar minutos. Salvar ativa. Fora da edição, B por 1 s liga ou desliga |
| Ajustes | A troca o parâmetro, B muda o valor, B por 1 s salva e sai. Zere o foco ou descanso antes de alterar sua duração |
| Meu pet, Diário, Conquistas, Expressões | A percorre as páginas. B retorna ao menu |
| Cor ou tamanho | A prévia, B salvar |
| Acessórios | A prévia, B comprar ou equipar |

Foco de 15, 25, 45 ou 50 min. Descansos de 30, 45, 60, 90, 120 ou 180 s. Meta de 1 a 20 copos de 250 ml. Lembretes de água desligados inicialmente, configuráveis para 30, 60, 90 ou 120 min. Os alertas de água param ao atingir a meta e o intervalo é suspenso no sono com horário válido. Os alertas são visuais. A adia por cinco minutos e B fecha. Adiamentos simultâneos compartilham o prazo mais recente. Fechar não soma um copo.

Os alarmes diários e a virada de data precisam de horário sincronizado. Sem relógio, o timer relativo e o registro manual funcionam. Se estiver desligado na hora, o pet não desperta nem recupera alarmes perdidos. Temporizadores ativos, voltas e adiamentos não sobrevivem ao desligamento. Os copos seguem a gravação periódica de até dez minutos. Após reiniciar, um alarme pode se repetir se ainda estiver no mesmo minuto.


## Testes locais

Cada arquivo .cpp em tests é um programa independente. Compile core.cpp, life.cpp, assistant.cpp e arcade.cpp com C++17 para testar a lógica sem hardware. faces.cpp exporta frames de referência.

## Referências técnicas

- [Apple Media Service](https://developer.apple.com/library/archive/documentation/CoreBluetooth/Reference/AppleMediaService_Reference/Specification/Specification.html)
- [Apple Notification Center Service](https://developer.apple.com/library/archive/documentation/CoreBluetooth/Reference/AppleNotificationCenterServiceSpecification/Appendix/Appendix.html)
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)
- [Open-Meteo](https://open-meteo.com/)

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

