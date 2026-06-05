# Sistema IoT Seguro com Mitigação Anti-Brute Force (ESP32)

Este projeto consiste em um sistema embarcado desenvolvido para o ecossistema ESP32 utilizando o framework Arduino. O foco principal é a **Segurança em Dispositivos IoT**, implementando uma camada de defesa baseada em tempo (Anti-Brute Force) que mitiga riscos de acessos não autorizados ao Access Point (AP) do dispositivo.

O projeto simula um ambiente onde o dispositivo aguarda uma conexão segura por um tempo determinado. Caso nenhuma conexão válida seja estabelecida dentro da janela de tempo, o sistema interpreta o cenário como uma possível varredura/tentativa de ataque, desativa a interface de rede e entra em estado de bloqueio físico e lógico.

---

## 🛠️ Recursos e Funcionalidades

*   **Access Point Seguro:** Criação de uma rede Wi-Fi restrita para conexões autorizadas.
*   **Mecanismo de Defesa Ativa:** Monitoramento do tempo de exposição da rede (Janela de 60 segundos).
*   **Isolamento de Rede (Network Isolation):** Desativação completa do Wi-Fi (`WiFi.softAPdisconnect`) caso o tempo limite seja excedido sem clientes autenticados.
*   **Feedback Visual via Hardware:** Utilização de LEDs para representar o estado atual do sistema:
    *   🟢 **LED Verde:** Dispositivo conectado e operando de forma autorizada.
    *   🟡 **LED Amarelo:** Modo de escuta ativa (Aguardando conexão).
    *   🔴 **LED Vermelho:** Alerta de segurança ativado (Sistema bloqueado e isolado).

---

## ⚙️ Arquitetura de Hardware e Pinagem (ESP32)

| Componente | Pino ESP32 | Função |
| :--- | :--- | :--- |
| **LED Verde** | GPIO 32 | Conexão autorizada estabelecida |
| **LED Amarelo** | GPIO 18 | Status: Aguardando conexão |
| **LED Vermelho** | GPIO 26 | Status: Alerta de Bloqueio/Defesa Ativada |

---

## 🚀 Como Executar o Projeto

### Pré-requisitos
*   Placa ESP32 (DevKit v1 ou similar).
*   Arduino IDE ou VS Code com a extensão PlatformIO instalada.
*   3x LEDs e 3x Resistores (sugerido 220Ω ou 330Ω).

### Passo a Passo
1. Clone este repositório para sua máquina local.
2. Abra o arquivo localizado em `src/` na sua IDE de preferência.
3. No arquivo principal, configure as credenciais desejadas para o seu Access Point:
```cpp
   const char* ssid = "NOME_DO_SEU_DISPOSITIVO";
   const char* password = "SUA_SENHA_SEGURA";
