# Instalação

Arduino IDE 2.x: instale o pacote de placas esp32 da Espressif pelo gerenciador, selecione ESP32 Dev Module e a porta USB. Instale PubSubClient (Nick O'Leary) e ArduinoJson 7 pelo gerenciador de bibliotecas. Abra smart_light.ino. Copie secrets.example.h para secrets.h e preencha Wi-Fi, broker, usuário, senha e CA PEM do broker. Não publique secrets.h. Use broker privado com MQTT TLS (normalmente 8883) e WSS (porta e caminho dependem do provedor), ACL restrita aos tópicos smartlight/* e contas próprias. Configure o mesmo DEVICE_ID no aplicativo. O firmware exige sincronização NTP e certificado válido; não desative TLS.

## Ligação de baixa tensão

| Componente | ESP32 |
|---|---|
| PIR OUT (nível máximo 3,3 V) | GPIO 27 |
| PIR GND | GND |
| PIR VCC | alimentação conforme módulo (HC-SR501 geralmente 5 V) |
| GPIO 26 | resistor 330 Ω → ânodo LED |
| Cátodo LED | GND |

Confirme a tensão de saída do PIR antes de conectar. Aguarde estabilização do sensor (tipicamente 30–60 s). Não conecte rede elétrica diretamente. Faça upload e abra monitor serial a 115200. No dashboard, Ajustes, informe host sem protocolo, porta WSS, caminho (ex.: /mqtt), credenciais e ESP32-01. Conecte e aguarde status online. Para rede elétrica, procure profissional qualificado.
