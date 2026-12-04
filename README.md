# SMART LIGHT — Iluminação Inteligente

**Instituto Federal do Pará — Campus Bragança** | Projeto acadêmico de Internet das Coisas

Esta é a versão organizada para publicação no **GitHub Pages**, adaptada ao projeto SMART LIGHT: painel web responsivo, modo demonstração, integração MQTT por WebSocket seguro (WSS), documentação e exemplo de firmware para ESP32.

Sistema de iluminação inteligente com ESP32 e sensor PIR. O objetivo é automatizar a iluminação, permitir controle remoto e estudar comunicação MQTT, reduzindo acionamentos desnecessários. O projeto não mede consumo elétrico.

## Executar

1. Extraia o ZIP e abra a pasta Smart-Light.
2. Execute `python -m http.server 8000` nessa pasta.
3. Acesse http://localhost:8000. O modo demonstração inicia automaticamente; não exige broker.
4. Simule movimento, depois ausência. Selecione 10 s e observe o desligamento. Em Manual, use Ligar/Desligar.

## Hardware e integração

ESP32 DevKit, PIR HC-SR501, LED, resistor de 330 Ω, protoboard e jumpers. A automação roda no ESP32; o broker conecta o dispositivo ao navegador. Veja [instalação](docs/instalacao.md), [arquitetura](docs/arquitetura.md), [funcionamento](docs/funcionamento.md) e [protocolo](docs/comunicacao-mqtt.md).

## Publicação no GitHub Pages

> Envie o conteúdo da pasta `Smart-Light` para a raiz do repositório. Não envie a pasta ZIP como um único arquivo: o GitHub Pages precisa encontrar `index.html` na raiz.

Crie um repositório público vazio chamado `Smart-Light` no GitHub. Na pasta extraída:

```sh
git init
git add .
git commit -m "SMART LIGHT v2.0.0"
git branch -M main
git remote add origin https://github.com/SEU-USUARIO/Smart-Light.git
git push -u origin main
```

Em Settings → Pages → Build and deployment, selecione Deploy from a branch, main, /(root), Save. Abra `https://SEU-USUARIO.github.io/Smart-Light/` após a publicação. Android: menu do Chrome → instalar aplicativo/adicionar à tela inicial. iPhone: Safari → Compartilhar → Adicionar à Tela de Início. O modo demonstração funciona offline após o cache inicial; MQTT requer rede e biblioteca CDN disponível.

## Estrutura

- `index.html`, `css/`, `js/`: aplicação responsiva HTML/CSS/JS.
- `assets/`: ícones próprios e espaço para marca oficial.
- `manifest.json`, `service-worker.js`: PWA.
- `esp32/smart_light/`: firmware Arduino e modelo de configuração.
- `docs/`: documentação técnica.
- `tests/`: testes automatizados e roteiro físico.

## Equipe

- Integrante 1: __________________
- Integrante 2: __________________
- Integrante 3: __________________
- Professor(a): __________________

## Validação e limitações

Execute `npm test` com Node.js 18+. O firmware exige compilação e teste na placa; broker e credenciais devem ser fornecidos. O símbolo oficial do IFPA está incluído em `assets/images/ifpa-symbol.png`; o cabeçalho apresenta a marca institucional e o nome SMART LIGHT lado a lado. A aplicação não confirma fisicamente emissão de luz: confirma o estado lógico da saída informado pelo ESP32. O histórico registra eventos recebidos no navegador, não constitui registro completo durante desconexões.

## Versão 2.0.2 — cabeçalho institucional IFPA

Dashboard com cartões navegáveis, menu de seis telas, navegação inferior de três opções e lâmpada com efeito luminoso. Para executar localmente, use `python -m http.server 8000` na raiz e abra http://localhost:8000. Não abra index.html diretamente por file://. O modo demonstração não exige broker nem ESP32. A conexão real exige internet para carregar MQTT.js e um broker WSS configurado. A identidade visual do IFPA está incluída localmente no pacote, sem depender de imagens hospedadas em sites externos.
