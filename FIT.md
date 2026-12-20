# Arquedy Fit • instalação e validação

Use as duas versões compatíveis antes de ativar o vínculo. A integração é opcional. O Ritmo continua sendo a fonte dos dados e o único serviço que consulta a IA.

## VPS

1. Faça backup do banco do Ritmo. Gere uma chave aleatória exclusiva com `openssl rand -hex 32` e guarde o mesmo valor em `RITMO_ARQUEDY_KEY` nos ambientes de execução dos dois servidores. Nunca inclua o segredo na imagem Docker, no navegador ou na placa.
2. Na API do Mini, defina também `RITMO_URL=https://ritmo.samuellima.dev.br/api/arquedy` em `api/.env`. Use o endereço público: nesta VPS o Ritmo (rede `bridge`, porta 3012 só em 127.0.0.1 do host) e a API do Mini (rede `arquedy_default`) não se enxergam, então nome do contêiner e localhost não funcionam. O gateway se identifica como `ArquedyGateway/1.0`, porque o Cloudflare recusa o agente padrão do Python (erro 1010). Para usar a rede interna seria preciso ligar os dois contêineres na mesma rede a cada recriação e usar a porta interna 3000, não a 3012. Mantenha o API_TOKEN atual. Não abra portas públicas adicionais.
3. Recrie os dois serviços com os novos ambientes. Confira que o processo do Ritmo recebeu a chave sem imprimir o valor. A tabela fit_device e os gatilhos de limpeza são criados no primeiro uso. A rota da ponte é POST /v1/ritmo/sincronizar. /v1/resumo continua igual.
4. No arquivo local Private.h, use ARQ_API_URL com HTTPS terminado em /v1/resumo e ARQ_API_TOKEN da API do Mini. O novo endereço é derivado desse URL. Compile para ESP32-C3 e grave por USB. Não publique o arquivo privado. Sem API, use Treino local.

## Operação

- No Mini abra Ritmo e aperte B. O código dura cinco minutos. Em Perfil → Arquedy Mini no Ritmo, confirme o código. Existe um vínculo por conta. A chave individual do dispositivo fica na NVS e apenas seu hash no servidor. Não compartilhe a placa vinculada.
- Inicie a sessão no Ritmo. O painel recebe as alterações por consulta periódica (15 s nas telas Fit, 60 s no rosto em Mesa). B em Ritmo antecipa a consulta e acorda o Wi-Fi. No modo portátil a rede pode dormir. A ficha contém até 48 registros abertos por lote. Para fichas maiores, conecte novamente ao terminar o lote. O contador da sessão começa ao iniciar no Ritmo.
- A confirma a quantidade e a carga mostradas. B por um segundo entra no ajuste e avança campos. A diminui, B aumenta, em passos de uma repetição, um minuto ou 0,5 kg. Ajustar sozinho não envia a série, mas o ajuste é mantido nas atualizações até a confirmação. O descanso é local. Para cardio o Mini registra minutos inteiros. Depois das 23h o Mini só hiberna dez minutos após a última ação no Treino Ritmo, com o descanso encerrado e a fila enviada ou sem rede. Distância, calorias e outros detalhes ficam no Ritmo.
- A fila persistente comporta 64 operações. Cada confirmação é enviada em ordem, uma por vez. Sem hora válida após reinicialização, reconecte para ajustar o relógio. Não encerre a sessão pelo celular com fila pendente. Quando os valores divergem, a sessão já terminou ou o Ritmo recusa o registro (por exemplo, mais de 100 copos no dia), a fila para em **Conflito na fila**. Se o servidor não responder por cerca de seis minutos seguidos com Wi-Fi, ela para em **Fila sem resposta**. Em Ritmo, B tenta de novo. Antes de descartar, compare com o aplicativo e registre manualmente qualquer dado faltante. Só então, em Ritmo, segure B por três segundos para descartar o primeiro evento. Trocar o exercício no celular não trava a fila: a série é gravada no exercício novo. Se o celular salvar a sessão enquanto o Mini envia séries, o Ritmo junta as duas versões sem perder as séries do Mini.
- O painel mostra peso atual, variação desde a primeira medição, meta, semana desde segunda-feira, minutos de cardio e nível. A hidratação usa a meta da Jornada. A+B por dois segundos nas telas Fit adiciona 250 ml. B por um segundo em Hidratação desfaz o último copo lançado pelo Mini no dia. Registros do navegador são desfeitos nele.
- O texto de IA é um trecho de até 180 caracteres da última análise de treino validada após o vínculo, disponível por 30 dias. Não há nova consulta, alimentação, missões fitness nem demonstrações de exercício no Mini.
- Antes de trocar de dono, sincronize, revogue em Perfil e conecte o Mini até o código voltar. O modo offline mantém dados locais até a reconexão. Apague a memória da placa antes de transferi-la se não conseguir reconectar.

## Testes de bancada

1. Com conta de teste e sem vínculo, confirme a autonomia dos dois apps. Teste PIN errado, correto e reutilizado.
2. Inicie uma ficha curta. Ajuste a primeira série, confirme, pause e retome o descanso. Verifique carga planejada e realizada no navegador.
3. Desligue o Wi-Fi depois de baixar a ficha. Confirme duas séries e um copo. Reconecte, aguarde fila zero e confira que cada registro aparece uma só vez. Repita com reinício e com uma alteração simultânea no celular.
4. Desfaça a água, confirme a meta compartilhada e verifique a troca de dia. Confira a mudança de nível ao fechar o terceiro treino. Valide o resumo depois de uma avaliação normal.
5. Teste as duas partidas, o painel, a hibernação, a agenda e o resumo antigo. Meça RAM livre durante HTTPS (tela Sistema, linha **HTTPS min**: menor RAM livre e menor bloco, em KB, desde que ligou), espaço da NVS (linha **NVS liv / usa**: entradas livres e usadas) e autonomia em Mesa e Portátil. As duas linhas só leem: nada é gravado na flash por medição. Revogue e confirme o bloqueio.
