# Arquitetura

```mermaid
flowchart TD
 PIR --> ESP32
 ESP32 --> LED
 ESP32 <-->|MQTT TLS| Broker
 Broker <-->|MQTT WSS| PWA
```

A aplicação estática usa MQTT.js e não requer servidor web próprio além do GitHub Pages. O ESP32 é a autoridade sobre estados e executa automação local. O broker usa mensagens retidas para estados e Last Will para offline. A interface não altera estados físicos de forma otimista; aguarda mensagens do ESP32. A confirmação é correlacionada pelo identificador de comando. Conexões de rede síncronas da biblioteca podem introduzir pausas breves; o temporizador de automação usa millis().
