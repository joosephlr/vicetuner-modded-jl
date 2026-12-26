# ViceTuner Modded JL

Protótipo independente em C11 do ciclo de clima. Ainda sem integração com o jogo, interface web ou executável para PS5.

## Ciclo

A cada atualização, jl_weather_tick recebe o estado inicializado com zeros, a opção ligada ou desligada, a prioridade da missão, os segundos simulados decorridos e uma semente inicial. O chamador deve excluir pausas e saltos de relógio. O resultado zero indica que o controle deve ser devolvido ao jogo. Uma missão congela a contagem. Desligar reinicia o ciclo.

A ordem segue as 17 condições descritas em [World do Leonida](https://github.com/lowbit/leonida-enhanced-edition/blob/main/src/world_rows.h). Os números são posições internas do ciclo.

| Posição | Clima |
|---|---|
|1|Ensolarado|
|2|Céu limpo|
|3|Nuvens dispersas|
|4|Nublado|
|5|Encoberto|
|6|Névoa seca|
|7|Névoa leve|
|8|Nevoeiro|
|9|Garoa|
|10|Pancadas de chuva|
|11|Chuva|
|12|Chuva forte|
|13|Tempestade elétrica|
|14|Tempestade tropical|
|15|Furacão|
|16|Granizo|
|17|Tempestade de areia|

A duração varia de 600 a 900 segundos simulados por etapa. Depois da última, o ciclo retorna à primeira.

## Testes locais

```sh
cc -std=c11 -Wall -Wextra -Werror tests/weather_cycle.c -o weather-test
./weather-test
```

Os testes verificam a lógica isolada. O projeto ainda não inclui o [ViceTuner](https://github.com/HSgod/ViceTuner) nem o código do Leonida.
