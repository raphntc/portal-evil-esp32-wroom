<div align="center">

# WIFI-EVIL-ESP32-WROOM

### Firmware unificado de seguranca Wi-Fi para ESP32-WROOM

*Adaptado do [VEXZORD-M5STICK-S3](https://github.com/z3r4kdev/VEXZORD-M5STICK-S3) para a placa ESP32-WROOM.*

<br>

[![Platform](https://img.shields.io/badge/platform-ESP32--WROOM-000000?style=for-the-badge&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![Language](https://img.shields.io/badge/C%2B%2B-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/license-MIT-green?style=for-the-badge)](LICENSE)
[![Purpose](https://img.shields.io/badge/uso-educacional-blue?style=for-the-badge)](#-aviso-legal-e-etico)

<br>

> [!WARNING]
> **Projeto estritamente educacional.** Existe para **estudo, pesquisa e conscientizacao**
> sobre seguranca de redes Wi-Fi. **Nao** e um tutorial de ataque e **nao** deve ser usado
> contra pessoas, dispositivos ou redes sem **autorizacao formal por escrito**.
> Leia o [Aviso legal e etico](#-aviso-legal-e-etico) antes de tudo.

</div>

<br>

## Sumario

<table>
<tr>
<td>

- [O que este projeto demonstra](#-o-que-este-projeto-demonstra)
- [Funcionalidades](#-funcionalidades)
- [Estrutura do repositorio](#-estrutura-do-repositorio)
- [Pre-requisitos](#-pre-requisitos)

</td>
<td>

- [Como usar](#-como-usar)
- [Dashboard de operador](#-dashboard-de-operador)
- [Aviso legal e etico](#-aviso-legal-e-etico)
- [Como se defender](#-como-se-defender-dessas-tecnicas)

</td>
<td>

- [Uso responsavel em laboratorio](#-uso-responsavel-em-laboratorio)
- [Legado](#-sketches-legados)
- [Licenca](#-licenca)
- [Autor](#-autor)

</td>
</tr>
</table>

<br>

## O que este projeto demonstra

O firmware **portal-evil** e uma adaptacao do VEXZORD para o ESP32-WROOM. Ele unifica
portal cativo, evil twin (com deauth automatico), scanner Wi-Fi e um dashboard completo
de operador em um unico sketch. Tudo e controlado pelo navegador -- nao precisa de tela
LCD nem botoes.

O foco e **entender o mecanismo** para reconhece-lo, testa-lo com autorizacao e --
principalmente -- **defender** redes contra ele.

<br>

## Funcionalidades

<table>
  <thead>
    <tr>
      <th width="200">Recurso</th>
      <th>Descricao</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><b>8 Templates de Portal</b></td>
      <td>Facebook, Google, Microsoft, Amazon, Instagram, Windows Update, Chrome Update e um template generico. Selecionavel via <code>/settings</code>.</td>
    </tr>
    <tr>
      <td><b>Evil Twin</b></td>
      <td>Clona o SSID de uma rede real escaneada e envia frames de deauth automaticamente ao AP original, forcando clientes a migrar para o AP falso.</td>
    </tr>
    <tr>
      <td><b>Smart Portal</b></td>
      <td>Detecta o dominio alvo pelo header <code>Host</code> e serve automaticamente o template correspondente (Google, Facebook, etc.).</td>
    </tr>
    <tr>
      <td><b>JS Form Inject</b></td>
      <td>Injeta um script em todas as paginas do portal que captura silenciosamente qualquer submissao de formulario.</td>
    </tr>
    <tr>
      <td><b>Evil Redirect</b></td>
      <td>Redireciona (302) todo trafego HTTP das vitimas para uma URL customizada.</td>
    </tr>
    <tr>
      <td><b>Dashboard Admin</b></td>
      <td>Painel web completo com estatisticas em tempo real, tabela de capturas, scanner Wi-Fi, controle do Evil Twin e log HTTP. Protegido por HTTP Basic Auth.</td>
    </tr>
    <tr>
      <td><b>Persistencia (NVS + SPIFFS)</b></td>
      <td>Todas as configuracoes sao salvas em NVS. Credenciais capturadas persistem em SPIFFS e sobrevivem a reboots.</td>
    </tr>
    <tr>
      <td><b>Exportacao CSV / JSON</b></td>
      <td>Exporte todo o historico de capturas como CSV ou JSON diretamente pelo dashboard.</td>
    </tr>
    <tr>
      <td><b>Webhook Exfil</b></td>
      <td>Envia cada captura em tempo real para Discord, Telegram ou URL customizada via AP+STA simultaneo.</td>
    </tr>
    <tr>
      <td><b>OTA Update</b></td>
      <td>Atualize o firmware pelo navegador sem cabos (<code>/ota</code>).</td>
    </tr>
    <tr>
      <td><b>MAC Randomizer</b></td>
      <td>Randomiza o MAC do AP a cada inicio do portal.</td>
    </tr>
    <tr>
      <td><b>HTTP Logger</b></td>
      <td>Registra as ultimas 60 requisicoes HTTP feitas pelos clientes conectados.</td>
    </tr>
    <tr>
      <td><b>API REST</b></td>
      <td>Endpoint <code>/api/status</code> retorna JSON com todas as metricas para integracao com scripts.</td>
    </tr>
    <tr>
      <td><b>Scanner Wi-Fi</b></td>
      <td>Escaneia redes proximas com SSID, BSSID, canal e RSSI. Permite iniciar Evil Twin diretamente da tabela.</td>
    </tr>
  </tbody>
</table>

<br>

## Estrutura do repositorio

```
portal-evil-esp32-wroom/
├── portal-evil/
│   ├── portal-evil.ino            # Firmware unificado (principal)
│   └── templates.h                # Templates HTML dos portais cativos
├── captive-portal/
│   └── captive-portal.ino         # [Legado] Portal cativo simples
├── NetworkDeAuth/
│   └── NetworkDeAuth.ino          # [Legado] Deauth standalone
├── .gitignore
├── LICENSE
└── README.md
```

O sketch principal e `portal-evil/portal-evil.ino`. Os sketches em `captive-portal/` e
`NetworkDeAuth/` sao mantidos como referencia historica.

<br>

## Pre-requisitos

<table>
<tr><td><b>Hardware</b></td><td>Placa <b>ESP32-WROOM</b> (ou qualquer ESP32 com Wi-Fi) -- sua, usada exclusivamente em laboratorio fechado.</td></tr>
<tr><td><b>Software</b></td><td><b>Arduino IDE 2.x</b> com o core ESP32 (Espressif), ou PlatformIO.</td></tr>
<tr><td><b>Bibliotecas</b></td><td>Nenhuma externa -- usa apenas bibliotecas do core ESP32 (WiFi, WebServer, DNSServer, SPIFFS, Preferences, Update, HTTPClient).</td></tr>
</table>

<br>

## Como usar

1. Abra `portal-evil/portal-evil.ino` no Arduino IDE.
2. Selecione a placa **ESP32 Dev Module** (ou sua variante WROOM).
3. Compile e faca upload.
4. Conecte-se ao Wi-Fi **"Wi-Fi Gratis"** (SSID padrao).
5. Acesse `http://172.0.0.1/admin` no navegador.
6. Login padrao: `admin` / `admin123`.

> [!TIP]
> Altere o usuario e senha do dashboard imediatamente em `/settings`.

<br>

## Dashboard de operador

O dashboard (`/admin`) oferece:

| Pagina | Rota | Descricao |
|---|---|---|
| Dashboard | `/admin` | Visao geral: capturas, clientes, uptime, scanner Wi-Fi, Evil Twin |
| Settings | `/settings` | Todas as configuracoes: SSID, template, webhook, post-connection, seguranca |
| Export CSV | `/export.csv` | Download do historico completo em CSV |
| Export JSON | `/export.json` | Download do historico completo em JSON |
| OTA Update | `/ota` | Upload de firmware .bin pelo navegador |
| API Status | `/api/status` | JSON com todas as metricas (para scripts/automacao) |

<br>

## Aviso legal e etico

> [!CAUTION]
> **Operar estas tecnicas contra redes, dispositivos ou pessoas sem autorizacao e crime.**

No Brasil, dependendo da conduta, pode haver enquadramento em:

| Norma | Alcance |
|---|---|
| **Lei n 12.737/2012** (*"Carolina Dieckmann"*) | Invasao de dispositivo informatico e interceptacao de dados. |
| **Lei n 12.965/2014** (Marco Civil) | Protecao de dados e comunicacoes. |
| **Lei n 13.709/2018** (LGPD) | Tratamento indevido de dados pessoais. |
| Codigo Penal | Estelionato e interrupcao de servico. |

O autor e os contribuidores **nao se responsabilizam** por qualquer uso indevido. Ao usar este
material, voce assume integralmente a responsabilidade legal por seus atos.

**Use somente em equipamentos e redes que voce possui, ou sob contrato/escopo de pentest
autorizado por escrito.**

<br>

## Como se defender dessas tecnicas

A parte mais valiosa do estudo.

<details open>
<summary><b>Contra captive portals / evil twins</b></summary>

<br>

- Desconfie de redes Wi-Fi abertas que pedem login; **nunca** informe senhas reais nelas.
- Prefira redes com **WPA2/WPA3** e verifique o certificado em portais corporativos.
- Use **VPN** em redes nao confiaveis.
- Em ambientes corporativos, faca *wireless monitoring* para detectar **rogue APs**
  (SSIDs duplicados, BSSIDs inesperados).

</details>

<details open>
<summary><b>Contra deauthentication (DoS)</b></summary>

<br>

- Habilite **802.11w (Management Frame Protection / PMF)** no AP e nos clientes.
  O **WPA3 ja exige PMF**.
- Monitore picos anormais de quadros de *deauth*/*disassoc* com um IDS wireless
  (ex.: **Kismet**, **nzyme**).
- Prefira redes cabeadas para servicos criticos.

</details>

<br>

## Uso responsavel em laboratorio

```mermaid
flowchart LR
    A[Lab isolado<br/>so equipamentos seus] --> B[Pagina generica<br/>sem marcas]
    B --> C[Documentar<br/>como relatorio de pentest]
    C --> D[Apagar dados<br/>coletados apos analise]
```

1. Monte um **laboratorio isolado** -- AP e clientes **seus**, sem outras redes ou pessoas no alcance do radio.
2. Use **paginas genericas**, sem imitar marcas (selecione o template "Generic" em `/settings`).
3. Documente como um relatorio de pentest: objetivo, escopo, evidencias, mitigacao.
4. **Apague** quaisquer dados coletados em teste apos a analise (use `/clear` no dashboard).

<br>

## Sketches legados

Os sketches originais sao mantidos como referencia:

- `captive-portal/` -- Portal cativo basico com pagina Facebook hardcoded.
- `NetworkDeAuth/` -- Deauth + Evil Twin com interface web separada.

O firmware unificado em `portal-evil/` substitui ambos com funcionalidades muito superiores.

<br>

## Licenca

Distribuido sob a **Licenca MIT** -- veja [`LICENSE`](LICENSE).

A licenca cobre o codigo; **nao** autoriza uso ilicito. As restricoes legais acima prevalecem
sobre qualquer permissao de uso do software.

<br>

## Autor

<div align="center">

**Raphael Marques**

[![GitHub](https://img.shields.io/badge/GitHub-z3r4kdev-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/z3r4kdev)

*Profissional de TI com foco em seguranca da informacao e red teaming.*

<br>

Baseado no [VEXZORD-M5STICK-S3](https://github.com/z3r4kdev/VEXZORD-M5STICK-S3).

Contribuicoes que melhorem o valor **educacional e defensivo** do projeto sao bem-vindas.

</div>
