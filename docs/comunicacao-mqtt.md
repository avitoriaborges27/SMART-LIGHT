# Comunicação MQTT

Todos os payloads são JSON e incluem `device` igual ao DEVICE_ID. Exemplo de comando: `{"device":"ESP32-01","id":"uuid","on":true}`. Resposta: `{"device":"ESP32-01","id":"uuid","accepted":true,"on":true}`. Comandos não retidos; estados retidos. O navegador publica QoS 1, PubSubClient publica QoS 0. Comandos são atribuições idempotentes de estado, embora retransmissões possam reiniciar temporizadores.

| Tópico | Campos adicionais |
|---|---|
| smartlight/sensor | motion (bool), count (int), remaining (ms) |
| smartlight/lampada/estado | on (bool), id/accepted quando resposta |
| smartlight/lampada/comando | on (bool), id |
| smartlight/modo/comando | mode (AUTO/MANUAL/OFF), id |
| smartlight/modo/estado | mode, id/accepted quando resposta |
| smartlight/tempo/comando | seconds (10/30/60/120), id |
| smartlight/tempo/estado | seconds, id/accepted quando resposta |
| smartlight/status | online (bool) |
| smartlight/eventos | text (string) |

Use uma instalação por namespace smartlight; múltiplas placas com os mesmos tópicos retidos sobrescrevem estados. Para múltiplos projetos, use brokers/ACL isolados ou adapte o prefixo nos dois códigos. Nunca use broker público sem autenticação para controle real. Credenciais do navegador não são gravadas no repositório; senha fica em memória. O usuário e host são armazenados localmente. Não compartilhe credenciais administrativas.


## Direção de publicação e assinatura

| Componente | Publica (publish) | Assina (subscribe) |
|---|---|---|
| ESP32 | `smartlight/sensor`, `smartlight/lampada/estado`, `smartlight/modo/estado`, `smartlight/tempo/estado`, `smartlight/status`, `smartlight/eventos` | `smartlight/lampada/comando`, `smartlight/modo/comando`, `smartlight/tempo/comando` |
| Aplicativo web | `smartlight/lampada/comando`, `smartlight/modo/comando`, `smartlight/tempo/comando` | `smartlight/sensor`, `smartlight/lampada/estado`, `smartlight/modo/estado`, `smartlight/tempo/estado`, `smartlight/status`, `smartlight/eventos` |

O LED físico usa o tópico lógico da lâmpada (`smartlight/lampada/...`). O sensor PIR envia seu estado pelo tópico `smartlight/sensor`. O mapa também está visível na tela **Configurações** do aplicativo. Os tópicos são fixos nesta versão para evitar divergência entre o painel e o firmware.
