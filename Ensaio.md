# Tempos observados em 06/12/2026
A coleta de tempos.csv complementa o ensaio funcional e substitui a indicação de medição pendente no README. As colunas representam séries independentes. Foi usado um relógio externo em milissegundos durante a interação com as interfaces, sem sincronizar o relógio virtual do ESP32.

Sensor (média 888,5 ms): início antes do ajuste do potenciômetro e fim na primeira consulta em que monitor serial e HiveMQ exibiam a nova leitura. Inclui espera pela publicação periódica e consulta às telas. É uma aproximação mais ampla que o intervalo detecção–recepção.

Atuador (média 510 ms): início antes do clique em Publish e fim ao observar no monitor serial a transição emitida após digitalWrite. Houve reinício entre pares ON/OFF. Um ON bloqueado pela pausa foi excluído por não produzir transição. O LED representa a bomba. Não se mediu resposta hidráulica.

Os intervalos incluem automação, renderização e consulta. Não representam latência isolada da rede.
