# Arquedy Mini 0.9.0 • versão de teste

## Atualizar a placa

1. Extraia todo o ZIP em uma pasta nova. Abra **ArquedyMini/ArquedyMini.ino**. O programa principal é esse. TesteRadio é um segundo programa para isolar falhas.
2. No Arduino IDE, mantenha a placa, o tamanho de flash e a tabela de partições usados na versão 0.5. Deixe **Erase All Flash** desativado. Use o pacote esp32 da Espressif 3.3.10, NimBLE-Arduino 2.6.0, Adafruit GFX, Adafruit BusIO e Adafruit ST7735 and ST7789. Faça Verificar antes de enviar. A gravação substitui o firmware anterior. Se o tamanho exceder o limite, confira as partições e o backup antes de mudar a tabela. O perfil PlatformIO pressupõe uma placa compatível de 4 MB e Huge APP sem OTA.
3. Na primeira inicialização, sem rede salva, o firmware cria a rede temporária **Arquedy-Config**. Para definir uma rede inicial no computador, copie o [modelo de configuração](ArquedyMini/Private.h.example) para `ArquedyMini/Private.h` e edite somente a cópia. A rede salva pelo painel tem prioridade sobre esse arquivo. Não publique o arquivo local ou binários com credenciais. O projeto não configura criptografia de flash.

4. O pet preserva as chaves da 0.4 e da 0.5 e adiciona registros alternados de 620 bytes com CRC. A importação da 0.1 permanece disponível. O progresso comum é salvo a cada 10 minutos com mudanças. Eventos importantes antecipam o salvamento. Os relógios de atividades em andamento não são restaurados ao desligar.

## Abrir o painel no iPhone

Na tela do rosto, toque A. Passe por Relógio e Cronômetro até **Painel**, confirme com B. Aguarde a conexão. No Safari, na mesma rede local, digite http:// seguido do IP exibido. Digite no painel o código de 10 dígitos do pet. Ele muda ao reiniciar. Use somente em Wi-Fi particular de confiança, pois o servidor usa HTTP local. Não encaminhe portas para a internet.

Se não conectar, em Painel pressione B quando aparecer **Criar rede**. Conecte o telefone à rede Arquedy-Config usando o código WiFi mostrado no display. O outro código é para entrar no painel. Use o IP mostrado, abra Sistema e informe uma nova rede de 2,4 GHz. O ponto de acesso dura dez minutos. Se já estiver conectado, B desliga o Wi-Fi e outro toque o religa. Os dois códigos não fazem parte do backup.

- **Hoje** mostra o pet e permite enviar texto. A previsão usa a conexão do navegador e as coordenadas aproximadas informadas no painel. Ao tocar no botão, o navegador consulta o Open-Meteo e envia o resumo ao display. O pet não consulta o provedor sozinho.
- **Pet** ajusta nome, tamanho, cor, sarcasmo, sono, modo portátil e avisos do iPhone. O TFT usa uma fonte ASCII. Prefira mensagens sem acentos.
- **Rotina** permite personalizar três alarmes, metas, ciclos de foco, hidratação e calendário. O ajuste manual de data/hora funciona também pela rede do pet, em UTC−3. NTP pode corrigir a hora depois. Uma data futura incorreta afeta a sequência e as missões.
- **Dados** mostra os últimos 30 dias com atividade registrada e dez treinos encerrados. Baixe uma cópia .arq antes de restaurar. A restauração confere a estrutura e CRC, substitui os registros e reinicia. Use apenas cópias próprias da 0.9. A restauração grava blocos separados. Não desligue durante a escrita.
- **Sistema** exibe memória, conexão e firmware. Para OTA é necessária uma segunda partição de aplicativo compatível. Autorize segurando B por 3 s em Painel e envie em até 60 s apenas o .ino.bin de aplicação exportado da mesma placa. Use USB quando não houver partição. Não há assinatura digital da imagem. Use somente firmware compilado por você e alimentação estável.

## Bluetooth e o diagnóstico N0 E1

**Primeiro teste sem Wi-Fi**. Com a versão principal já gravada, mantenha B pressionado ao ligar e solte quando abrir Bluetooth. O objetivo é deixar apenas o rádio BLE em atividade durante a tentativa. Reiniciar sem segurar o botão volta ao modo normal. O teste não apaga a rede.

Escolha B para **Arquedy9** (AMS) ou A para **Arq Som** (HID de mídia). Reinicie para trocar. Os nomes compartilham o rádio. Se o iPhone tiver um vínculo antigo em Meus Dispositivos, esqueça-o. Para limpar os pares BLE do pet, segure B por 3 s no diagnóstico e confirme com B. Isso exclui todos os vínculos BLE dele. Mantenha o iPhone perto. Aceite somente códigos coincidentes e confirme no pet com B. A cancela.

Se ficar em **N0 E1**, o firmware não recebeu o evento de conexão. Não há evidência suficiente para atribuir a causa à antena ou ao telefone. Para testar uma implementação diferente, abra **TesteRadio/TesteRadio.ino**, grave com a mesma tabela, sem apagar a flash, procure MiniTeste e digite o código se solicitado. Esse sketch usa a biblioteca BLE do pacote Espressif e um controle de play/pause, sem Wi-Fi, pet ou NimBLE-Arduino externo. Ele substitui temporariamente o programa principal. Depois, envie novamente ArquedyMini.ino. Não é necessário rodar o teste isolado para usar o restante do projeto.

No teste independente, N conta conexões, E1 indica anúncio, E2 conexão, E3 código, E4 autenticação e E5 desconexão. D informa erro quando disponível. No principal, U é a etapa anterior à desconexão, S o retorno do pedido de segurança e D o motivo de desconexão. E6 indica autenticação, E7 busca do AMS, E8 música pronta e E10 HID pronto.

A tela Música controla faixas e exibe progresso quando o iOS fornece os dados. Volume usa A para diminuir e B para aumentar. HID é só controle. AMS tenta ler a hora do telefone se ainda não houver hora válida. Se ativados no painel e autorizados pelo iOS, os avisos ANCS indicam chamada recebida, chamada perdida ou aviso genérico, sem ler nome, número nem conteúdo da mensagem. A aproximação é estimada pela intensidade do sinal. O Bluetooth permanece experimental.

## Botões e novidades

A avança, B confirma, A por 1 s volta ao rosto e ambos por 2 s abrem cores. O controle considera o momento de soltar. Na tela principal B faz carinho.

- **Jogos** traz Reflexo, Memória, Desvio, Pedra/Papel/Tesoura, Pesca, Equilíbrio, Corrida e Conta Rápida. A seleciona e B inicia. Siga a dica no display. Em Desvio escolha a pista livre. Em Pesca solte B na zona verde três vezes. Em Corrida alterne A e B. Na conta, A significa sim e B não. A tela final permite A para escolher outro e B para repetir. As oito primeiras vitórias diárias dão 10 XP e 2 moedas cada. Recordes de pontuação são maiores quando o resultado é melhor.
- **Semana** concede 10 moedas ao atingir 12 pontos. Uma vitória vale um e um foco concluído vale dois. Quatro novos selos acompanham primeira vitória, 25 vitórias, meta de foco e coleção completa. A virada usa data válida. **Coleção** vende bigode, tiara e diamante. Há detalhes visuais progressivos até o nível 50.
- **Personalidade** combina 72 frases-base com três finais, totalizando 216 variações. O pet observa os períodos de interação em faixas de quatro horas. As fases ponderam afinidade, atividades e preferência de sarcasmo. Datas especiais incluem Natal, Ano-Novo e 1º de abril.
- **Treino** começa com a primeira série em A. B curto controla o descanso. Segure B por 1 s e solte antes de 3 s para encerrar e registrar a sessão. O histórico não identifica exercícios nem carga. **Foco automático** alterna ciclos com pausas de 5 minutos, ou 15 após quatro ciclos. Durante a pausa, B pula e B por 3 s interrompe a sequência.
- **Energia**. Em modo portátil, a tela do rosto passa de 20 para 10 quadros/s e o Wi-Fi usa economia. Durante o sono são 5 quadros/s. O brilho físico e a detecção automática USB/bateria não estão disponíveis no esquema consultado. O LED do GPIO 11 indica conclusões de foco e descanso. A tela permanece visível.
- **Sistema** mostra RAM livre, flash, RSSI e estado do armazenamento. ArquedyMini/README.md detalha as demais funções.

## Ponte opcional para IA e status

No computador da mesma rede, inicie o Ollama com um modelo local já instalado. Use Python 3.10 ou mais recente. Substitua o IP e o nome do modelo no exemplo.

```
python Companion/arquedy.py 192.168.1.50 --modelo nome-do-modelo
```

Digite o código atual do painel no terminal e use Perguntar no Safari. A ponte consulta uma pergunta por vez e envia até 80 caracteres para o display. A pergunta fica em RAM por até dois minutos aguardando a ponte. Use Ctrl+C para encerrar. A ponte não inicia sozinha. Opcionalmente acrescente --status com a URL HTTPS de um endpoint seu que aceite HEAD para consultar o estado HTTP a cada cinco minutos. A ponte não instala serviços em VPS nem lê credenciais em servidores. Não foram implantadas integrações específicas com outros aplicativos.

## Estado dos testes

Foram verificados os tipos e a sintaxe dos dois sketches com Clang para RISC-V e os cabeçalhos instalados. Testes C++ em computador exercitam jogos, progresso, horários, menus offline e interpretação de mensagens simuladas. A compilação completa com o GCC da Espressif não foi possível por erro de realocação de DLL neste Windows. Não há .bin validado. Wi-Fi, renderização na placa, iPhone, consumo real, backup em flash, acesso pelo Safari, OTA, previsão e ponte com serviços reais ainda precisam de validação física ou de rede.

