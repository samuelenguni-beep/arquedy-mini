# API do Arquedy Mini (mudou de lugar)

A API que roda na VPS (resumo, agenda, Vida e a ponte `/v1/ritmo/sincronizar` do Arquedy Fit) fica no repositório [arquedy-mini-s3, pasta api](https://github.com/samuelenguni-beep/arquedy-mini-s3/tree/main/api). Instalação, Cloudflare Tunnel, testes e diagnóstico estão no [README de lá](https://github.com/samuelenguni-beep/arquedy-mini-s3/blob/main/api/README.md).

A cópia que existia aqui estava desatualizada e não é a que está no ar. O firmware deste repositório continua usando o mesmo contrato: `ARQ_API_URL` terminado em `/v1/resumo` e `ARQ_API_TOKEN` no `Private.h`.
