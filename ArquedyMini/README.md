# Arquedy Mini 0.9.0

Consulte LEIA-ME.md na raiz do pacote para instalar, testar o Bluetooth e abrir o painel. Os tempos de 1 s devem ser soltos antes dos 3 s.

## Funções e controles

A curto avança, B seleciona, A por 1 s volta ao rosto. Ambos por 2 s abrem cores. O toque individual é reconhecido ao soltar. Os tempos funcionam em segundo plano. A tela dos olhos continua sem indicador de bateria.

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
