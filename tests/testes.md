# Roteiro de testes físicos (pendente)

1. Compilar e gravar firmware; verificar GPIO 26 inicialmente LOW.
2. Conectar broker TLS e dashboard WSS; verificar estados retidos.
3. Em AUTO, movimentar diante do PIR; observar LED e dashboard; cessar movimento e verificar prazo.
4. Em MANUAL, ligar/desligar; confirmar resposta com id correspondente. Em OFF, movimento não liga LED.
5. Desligar Wi-Fi e confirmar automação local; verificar offline após Last Will e reconexão.
6. Testar senha incorreta, broker indisponível, comando inválido e timeout de confirmação.
7. Instalar PWA no Android/iPhone e testar modo demonstração offline após primeira carga.
