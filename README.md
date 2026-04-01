# Bebedouro Inteligente - Enchimento Automático 200ml

Projeto de um bebedouro inteligente com balança de precisão que enche automaticamente garrafas ou copos com aproximadamente **200ml** de água, utilizando sensor de peso (HX711), display LCD e controle via relé.

## Funcionalidades

- **Enchimento automático** de 200ml
- Detecção precisa de peso em gramas
- Controle manual da bomba com **um único botão**:
  - Clique rápido → Liga a bomba
  - Clique longo (1 segundo) → Desliga a bomba (modo emergência)
- Display LCD 16x2 com informações em tempo real:
  - Peso atual da garrafa
  - Status do enchimento
  - Mensagens claras ("Enchendo 200ml", "Esta cheia! :)", "Sem nada/vazia", etc.)
- Proteção contra peso negativo
- Tara automática na inicialização
- Monitoramento via Serial (para debug)

## Componentes Utilizados

- Arduino Uno (ou compatível)
- Célula de carga + módulo HX711
- Display LCD I2C 16x2
- Módulo Relé (para controlar a bomba de água)
- Botão push button (um único botão)
- Bomba de água 5V ou 12V (dependendo do seu relé)

### Pinos Utilizados

| Pino | Componente              |
|------|--------------------------|
| 2    | HX711 - SCK             |
| 3    | HX711 - DT              |
| 5    | Botão Único             |
| 8    | Relé (controle da bomba)|

**Endereço I2C do LCD:** `0x27` (alterar para `0x3F` se necessário)

## Como Usar

1. Faça o upload do código para o Arduino
2. Na inicialização, **remova qualquer peso** da balança (tara automática)
3. Coloque a garrafa/copo vazio na balança
4. Dê um **clique rápido** no botão para ligar a bomba
5. A bomba irá encher até atingir aproximadamente **280g** (200ml + peso da garrafa vazia)
6. Para parar em emergência, segure o botão por mais de 1 segundo

## Calibração

No código você encontrará estas constantes que podem ser ajustadas:

```cpp
const float FATOR_CALIBRACAO = 742.38;        // Ajuste conforme sua célula de carga
const float PESO_MINIMO_PARA_ENCHER = 80.0;
const float PESO_CHEIO_200ML = 280.0;         // Peso total quando estiver com ~200ml
const float PESO_VAZIO_ABSOLUTO = 30.0;


![1769999857758](https://github.com/user-attachments/assets/f3f35e8f-4cee-4b56-a971-781f0ec13157)


![1769999857626](https://github.com/user-attachments/assets/49c69002-ef71-4ab5-8cfa-1637f3d614e7)


https://github.com/user-attachments/assets/cc16e690-0e38-437f-a9b3-98a4a95a8b16

Slides
[Bebedouro_Inteligente_com_Arduino.pptx](https://github.com/user-attachments/files/24999165/Bebedouro_Inteligente_com_Arduino.pptx)


