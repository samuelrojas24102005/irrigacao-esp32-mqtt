# Irrigação inteligente com ESP32 e MQTT
Samuel Rojas · Objetos Inteligentes Conectados · Mackenzie

[Abrir a simulação no Wokwi](https://wokwi.com/projects/482676206267574273)

O potenciômetro no GPIO34 simula o sensor de umidade. O ESP32 converte a leitura de 12 bits em uma escala relativa inversa. O LED azul com resistor de 330 Ω no GPIO26 representa o comando da bomba. A simulação não mede vazão ou economia de água.

## Reprodução
Abra o projeto e pressione Play. Para recriar, copie sketch.ino e diagram.json para um projeto ESP32 Arduino e instale PubSubClient. Observe o monitor serial a 115200 baud. O ESP32 usa Wokwi-GUEST e MQTT via TCP em broker.hivemq.com, porta 1883. Aguarde MQTT online.

Assine `sr26demo783/irrigacao/#` em um cliente MQTT com identificador próprio. Sob esse prefixo, solo/umidade e bomba/estado são publicados aproximadamente a cada segundo. Envie texto sem retenção a bomba/comando. AUTO ativa o controle automático inicial. ON e OFF selecionam o modo manual. ON respeita a pausa e o limite superior. O broker é público, sem TLS ou autenticação nesta configuração. Use apenas em simulação. Para cópias simultâneas, altere o prefixo e o identificador do cliente.

## Ensaio funcional
Gire o potenciômetro até a leitura cair abaixo de 35%. Volte à faixa intermediária e ultrapasse 55% antes de 20 segundos. A saída deve ligar, manter o estado e desligar. Há limite de 20 segundos por ciclo e pausa de 120 segundos após desligar, no relógio simulado.

O arquivo resultados.csv registra a sequência observada no monitor serial. A mesma leitura de 47% ocorreu com a saída desligada e depois ligada, conforme o estado anterior. Isso demonstra a histerese.

## Medição de latência pendente
Grave cliente e simulador juntos. Faça quatro mudanças distintas de leitura e quatro comandos que alterem a saída. Para cada evento, divida a diferença de quadros pela taxa de gravação e multiplique por 1000 para obter ms. Compare leitura serial com recepção e envio com mudança do LED. O método inclui atraso visual.
