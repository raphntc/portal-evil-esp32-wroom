<div align="center">

```
██████╗  ██████╗ ██████╗ ████████╗ █████╗ ██╗         ███████╗██╗   ██╗██╗██╗     
██╔══██╗██╔═══██╗██╔══██╗╚══██╔══╝██╔══██╗██║         ██╔════╝██║   ██║██║██║     
██████╔╝██║   ██║██████╔╝   ██║   ███████║██║         █████╗  ██║   ██║██║██║     
██╔═══╝ ██║   ██║██╔══██╗   ██║   ██╔══██║██║         ██╔══╝  ╚██╗ ██╔╝██║██║     
██║     ╚██████╔╝██║  ██║   ██║   ██║  ██║███████╗    ███████╗ ╚████╔╝ ██║███████╗
╚═╝      ╚═════╝ ╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚══════╝    ╚══════╝  ╚═══╝  ╚═╝╚══════╝
                        ESP32-WROOM  ·  Wi-Fi Security Lab
```

### Firmware unificado de seguranca Wi-Fi ofensiva para ESP32-WROOM

*Adaptado do [VEXZORD-M5STICK-S3](https://github.com/raphntc/VEXZORD-M5STICK-S3) para a placa ESP32-WROOM.*

<br>

[![Platform](https://img.shields.io/badge/platform-ESP32--WROOM-000000?style=for-the-badge&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![Language](https://img.shields.io/badge/C%2B%2B-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/license-MIT-green?style=for-the-badge)](LICENSE)
[![Purpose](https://img.shields.io/badge/uso-educacional-blue?style=for-the-badge)](#-aviso-legal-e-etico)
[![Lines](https://img.shields.io/badge/linhas-1.378-blueviolet?style=for-the-badge)](#-arquitetura-do-firmware)

<br>

> [!WARNING]
> **Projeto estritamente educacional.** Existe para **estudo, pesquisa e conscientizacao**
> sobre seguranca de redes Wi-Fi. **Nao** e um tutorial de ataque e **nao** deve ser usado
> contra pessoas, dispositivos ou redes sem **autorizacao formal por escrito**.
> Leia o [Aviso legal e etico](#-aviso-legal-e-etico) antes de tudo.

</div>

---

<br>

## Sumario

<table>
<tr>
<td width="33%">

**Visao geral**
- [O que este projeto demonstra](#-o-que-este-projeto-demonstra)
- [Funcionalidades](#-funcionalidades)
- [Screenshots](#-screenshots)

</td>
<td width="33%">

**Tecnico**
- [Arquitetura do firmware](#-arquitetura-do-firmware)
- [Estrutura do repositorio](#-estrutura-do-repositorio)
- [Fluxo de ataque](#-fluxo-de-ataque-evil-twin)
- [Mapa de rotas HTTP](#-mapa-de-rotas-http)

</td>
<td width="33%">

**Uso e defesa**
- [Pre-requisitos](#-pre-requisitos)
- [Instalacao rapida](#-instalacao-rapida)
- [Configuracao via dashboard](#-configuracao-via-dashboard)
- [Aviso legal e etico](#-aviso-legal-e-etico)
- [Como se defender](#-como-se-defender-dessas-tecnicas)

</td>
</tr>
</table>

<br>

---

## O que este projeto demonstra

<table>
<tr>
<td width="80">

```
  ____
 /    \
| WIFI |
 \____/
  ||||
```

</td>
<td>

O firmware **portal-evil** e uma adaptacao do VEXZORD para o ESP32-WROOM. Ele unifica
**portal cativo**, **evil twin** (com deauth automatico), **scanner Wi-Fi** e um **dashboard
completo de operador** em um unico sketch de ~1.200 linhas.

Tudo e controlado pelo navegador -- nao precisa de tela LCD nem botoes. O ESP32 funciona
como um AP (Access Point) com servidor HTTP + DNS, capturando credenciais de qualquer
dispositivo que se conecte e tente navegar.

O foco e **entender o mecanismo** para reconhece-lo, testa-lo com autorizacao e --
principalmente -- **defender** redes contra ele.

</td>
</tr>
</table>

<br>

---

## Funcionalidades

<div align="center">

```
┌─────────────────────────────────────────────────────────────────┐
│                    PORTAL-EVIL  FEATURE MAP                     │
├──────────────┬──────────────┬──────────────┬────────────────────┤
│  CAPTIVE     │   ATTACK     │   EXFIL      │   MANAGEMENT      │
│  PORTAL      │   ENGINE     │   & EXPORT   │   & TOOLS         │
├──────────────┼──────────────┼──────────────┼────────────────────┤
│ 8 Templates  │ Evil Twin    │ Webhook      │ Admin Dashboard    │
│ Smart Portal │ Auto Deauth  │ CSV Export   │ HTTP Basic Auth    │
│ JS Inject    │ Wi-Fi Scan   │ JSON Export  │ OTA Update         │
│ Evil Redir   │ MAC Randomiz │ SPIFFS Logs  │ REST API           │
│ DNS Spoofing │ Chan Hopping │ Ring Buffer  │ NVS Persistence    │
│ Form Capture │ 802.11 Tx    │ STA Uplink   │ HTTP Logger        │
└──────────────┴──────────────┴──────────────┴────────────────────┘
```

</div>

<br>

<table>
  <thead>
    <tr>
      <th width="40" align="center">##</th>
      <th width="200">Recurso</th>
      <th>Descricao</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td align="center"><code>01</code></td>
      <td><b>8 Templates de Portal</b></td>
      <td>Facebook, Google, Microsoft, Amazon, Instagram, Windows Update, Chrome Update e um template generico Wi-Fi. Selecionavel via <code>/settings</code>. Cada template replica o visual do login original com alta fidelidade.</td>
    </tr>
    <tr>
      <td align="center"><code>02</code></td>
      <td><b>Evil Twin</b></td>
      <td>Clona o SSID de uma rede real escaneada e envia frames de <code>deauth</code> (802.11 management frames) automaticamente ao AP original, forcando clientes a migrar para o AP falso. Usa <code>esp_wifi_80211_tx()</code> com MAC spoofado e reason codes rotativos.</td>
    </tr>
    <tr>
      <td align="center"><code>03</code></td>
      <td><b>Smart Portal</b></td>
      <td>Detecta o dominio alvo pelo header <code>Host</code> da requisicao HTTP e serve automaticamente o template correspondente (se o cliente tentar acessar <code>accounts.google.com</code>, recebe o template Google, etc.).</td>
    </tr>
    <tr>
      <td align="center"><code>04</code></td>
      <td><b>JS Form Inject</b></td>
      <td>Injeta um script JavaScript transparente em todas as paginas do portal que captura silenciosamente qualquer submissao de formulario, independente do template ativo.</td>
    </tr>
    <tr>
      <td align="center"><code>05</code></td>
      <td><b>Evil Redirect</b></td>
      <td>Redireciona (HTTP 302) todo trafego HTTP das vitimas para uma URL customizada. Util para phishing direcionado ou paginas de manutencao falsas.</td>
    </tr>
    <tr>
      <td align="center"><code>06</code></td>
      <td><b>Dashboard Admin</b></td>
      <td>Painel web completo com tema dark, estatisticas em tempo real (capturas, clientes, uptime), tabela de credenciais, scanner Wi-Fi integrado, controle do Evil Twin e log HTTP. Protegido por HTTP Basic Auth.</td>
    </tr>
    <tr>
      <td align="center"><code>07</code></td>
      <td><b>Persistencia (NVS + SPIFFS)</b></td>
      <td>Todas as configuracoes sao salvas em NVS (Non-Volatile Storage) via <code>Preferences</code>. Credenciais capturadas persistem em SPIFFS (<code>/captures.log</code>) e sobrevivem a reboots. Log com compactacao automatica ao atingir 256 KB.</td>
    </tr>
    <tr>
      <td align="center"><code>08</code></td>
      <td><b>Exportacao CSV / JSON</b></td>
      <td>Exporte todo o historico de capturas como CSV (<code>/export.csv</code>) ou JSON (<code>/export.json</code>) diretamente pelo dashboard. Inclui timestamp, email e senha de cada captura.</td>
    </tr>
    <tr>
      <td align="center"><code>09</code></td>
      <td><b>Webhook Exfil</b></td>
      <td>Envia cada captura em tempo real para Discord, Telegram ou URL customizada. Usa modo AP+STA simultaneo -- o ESP32 mantem o portal ativo (AP) enquanto conecta a uma rede real (STA) para enviar os dados.</td>
    </tr>
    <tr>
      <td align="center"><code>10</code></td>
      <td><b>OTA Update</b></td>
      <td>Atualize o firmware pelo navegador sem cabos em <code>/ota</code>. Aceita upload de arquivo <code>.bin</code> e reinicia automaticamente apos o flash.</td>
    </tr>
    <tr>
      <td align="center"><code>11</code></td>
      <td><b>MAC Randomizer</b></td>
      <td>Randomiza o endereco MAC do AP a cada inicio do portal, dificultando fingerprinting e deteccao por IDS/IPS wireless.</td>
    </tr>
    <tr>
      <td align="center"><code>12</code></td>
      <td><b>HTTP Logger</b></td>
      <td>Registra as ultimas 60 requisicoes HTTP feitas pelos clientes conectados, incluindo metodo, host, URI e User-Agent. Ring buffer com sobrescrita automatica.</td>
    </tr>
    <tr>
      <td align="center"><code>13</code></td>
      <td><b>API REST</b></td>
      <td>Endpoint <code>/api/status</code> retorna JSON com todas as metricas do sistema: capturas, clientes, uptime, estado do Evil Twin, configuracoes ativas. Ideal para integracao com scripts e automacao.</td>
    </tr>
    <tr>
      <td align="center"><code>14</code></td>
      <td><b>Scanner Wi-Fi</b></td>
      <td>Escaneia ate 16 redes proximas com SSID, BSSID, canal, RSSI e tipo de encriptacao. Permite iniciar Evil Twin diretamente da tabela de resultados com um clique.</td>
    </tr>
  </tbody>
</table>

<br>

---

## Screenshots

<div align="center">

> *O dashboard e 100% web-based. Acesse de qualquer dispositivo conectado ao AP.*

```
┌──────────────────────────────────────────────────────────────────┐
│  PORTAL-EVIL Dashboard                      172.0.0.1/admin      │
├──────────────────────────────────────────────────────────────────┤
│                                                                  │
│  ┌────────────┐  ┌────────────┐  ┌────────────┐  ┌────────────┐ │
│  │ Captures   │  │ Clients    │  │ Uptime     │  │ Twin       │ │
│  │    12      │  │     3      │  │  01:24:30  │  │   ACTIVE   │ │
│  └────────────┘  └────────────┘  └────────────┘  └────────────┘ │
│                                                                  │
│  Captured Credentials                                            │
│  ┌──────────────┬──────────────┬────────────────────────────┐    │
│  │ Timestamp    │ Email        │ Password                   │    │
│  ├──────────────┼──────────────┼────────────────────────────┤    │
│  │ 00:14:22     │ user@gm...  │ ********                   │    │
│  │ 00:21:05     │ test@ya...  │ ********                   │    │
│  └──────────────┴──────────────┴────────────────────────────┘    │
│                                                                  │
│  Wi-Fi Networks              [Scan]                              │
│  ┌──────────────┬────┬───────┬────────────────────────────┐      │
│  │ SSID         │ CH │ RSSI  │ Action                     │      │
│  ├──────────────┼────┼───────┼────────────────────────────┤      │
│  │ MinhaRede    │  6 │ -42   │ [Start Evil Twin]          │      │
│  │ Vizinho_5G   │ 11 │ -68   │ [Start Evil Twin]          │      │
│  └──────────────┴────┴───────┴────────────────────────────┘      │
│                                                                  │
│  HTTP Log (last 60 requests)                                     │
│  ┌────────────┬──────┬──────────────────┬──────────────────┐     │
│  │ Time       │ Meth │ Host             │ URI              │     │
│  ├────────────┼──────┼──────────────────┼──────────────────┤     │
│  │ 00:14:20   │ GET  │ connectivit...   │ /generate_204    │     │
│  │ 00:14:21   │ GET  │ accounts.go...   │ /signin          │     │
│  └────────────┴──────┴──────────────────┴──────────────────┘     │
│                                                                  │
│  [Settings]  [Export CSV]  [Export JSON]  [OTA]  [Clear All]     │
└──────────────────────────────────────────────────────────────────┘
```

</div>

<br>

---

## Arquitetura do firmware

<div align="center">

```
┌─────────────────────────────────────────────────────────────────────────┐
│                        portal-evil.ino  (1.210 linhas)                  │
│                                                                         │
│  ┌─────────────┐  ┌──────────────┐  ┌──────────────┐  ┌─────────────┐ │
│  │  WiFi AP    │  │  DNS Server  │  │  Web Server  │  │  WiFi STA   │ │
│  │  (SoftAP)   │  │  (Wildcard)  │  │  (Port 80)   │  │  (Uplink)   │ │
│  └──────┬──────┘  └──────┬───────┘  └──────┬───────┘  └──────┬──────┘ │
│         │                │                  │                  │        │
│         ▼                ▼                  ▼                  ▼        │
│  ┌─────────────────────────────────────────────────────────────────┐    │
│  │                       REQUEST PIPELINE                          │    │
│  │                                                                 │    │
│  │   Vitima conecta  ──►  DNS wildcard resolve 172.0.0.1          │    │
│  │   Browser navega  ──►  WebServer recebe  ──►  Route match      │    │
│  │                                                                 │    │
│  │   ┌──────────────────────────────────────────────────────────┐  │    │
│  │   │  ROUTE DISPATCHER                                        │  │    │
│  │   │                                                          │  │    │
│  │   │  /post        ──►  addCapture()  ──►  SPIFFS + Webhook  │  │    │
│  │   │  /admin       ──►  requireAuth() ──►  dashboardPage()   │  │    │
│  │   │  /settings    ──►  requireAuth() ──►  settingsPage()    │  │    │
│  │   │  /twin        ──►  requireAuth() ──►  Evil Twin ctrl    │  │    │
│  │   │  /scan        ──►  requireAuth() ──►  performScan()     │  │    │
│  │   │  /ota         ──►  requireAuth() ──►  OTA upload        │  │    │
│  │   │  /api/status  ──►  requireAuth() ──►  JSON metrics      │  │    │
│  │   │  /*  (404)    ──►  logHttpRequest ──►  portalIndex()    │  │    │
│  │   └──────────────────────────────────────────────────────────┘  │    │
│  └─────────────────────────────────────────────────────────────────┘    │
│                                                                         │
│  ┌─────────────────┐  ┌──────────────────┐  ┌───────────────────────┐  │
│  │  STORAGE LAYER  │  │  ATTACK ENGINE   │  │  TEMPLATE ENGINE     │  │
│  │                 │  │                  │  │                       │  │
│  │  NVS (Prefs)   │  │  sendDeauthBurst │  │  templates.h (168 L) │  │
│  │  ├ cfgSsid     │  │  ├ Reason rotate │  │  ├ TPL_GOOGLE        │  │
│  │  ├ adminUser   │  │  ├ SeqNum incr   │  │  ├ TPL_MICROSOFT     │  │
│  │  ├ adminPass   │  │  ├ MAC spoof     │  │  ├ TPL_AMAZON        │  │
│  │  ├ template    │  │  └ Broadcast DA  │  │  ├ TPL_WINUPDATE     │  │
│  │  ├ webhook*    │  │                  │  │  └ TPL_CHROMEUPDATE  │  │
│  │  └ flags...    │  │  performScan()   │  │                       │  │
│  │                 │  │  ├ 16 networks   │  │  portalIndex()        │  │
│  │  SPIFFS (Flash) │  │  ├ SSID+BSSID   │  │  ├ Smart Portal      │  │
│  │  ├ captures.log│  │  ├ Channel+RSSI  │  │  ├ JS Form Inject    │  │
│  │  └ captures.tmp│  │  └ Encryption    │  │  ├ Evil Redirect      │  │
│  └─────────────────┘  └──────────────────┘  │  └ Template select   │  │
│                                              └───────────────────────┘  │
│  ┌──────────────────────────────────────────────────────────────────┐   │
│  │  LOOP()  -  Executado a cada iteracao                            │   │
│  │                                                                  │   │
│  │  dnsServer.processNextRequest()   // Resolve DNS wildcard        │   │
│  │  webServer.handleClient()         // Processa HTTP requests      │   │
│  │  sendDeauthBurst()                // Evil Twin deauth (1x/seg)   │   │
│  │  performScan()                    // Wi-Fi scan (cada 30s)       │   │
│  │  blinkHandler()                   // LED feedback                │   │
│  │  lifetimeCounter()                // Persistencia de uptime      │   │
│  └──────────────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────────────┘
```

</div>

<br>

### Modulos internos

O firmware e um unico arquivo `.ino` organizado em blocos logicos:

| Bloco | Linhas | Descricao |
|---|---|---|
| **Includes + Defines** | `1–50` | Bibliotecas do core ESP32, constantes de configuracao |
| **Estruturas de dados** | `50–105` | Ring buffers (`Capture[50]`, `HttpLogEntry[60]`), scanner (`ScannedNetwork[16]`), estado do Evil Twin |
| **Deauth engine** | `106–283` | Frame template 802.11, `sendDeauthBurst()` com reason codes rotativos (`1,4,5,8`) e sequence number incremental |
| **Capture pipeline** | `284–403` | `addCapture()`: salva em RAM (ring buffer) + persiste em SPIFFS + envia webhook + pisca LED. `compactCaptureLog()` para rotacao do log |
| **NVS persistence** | `404–460` | `loadSettings()` / `saveSettings()` -- 15+ parametros persistidos em flash via `Preferences` |
| **Auth + helpers** | `461–530` | `requireAuth()` (HTTP Basic), `csvField()`, `jsonStr()`, `attrEsc()`, formatadores |
| **Dashboard HTML** | `531–860` | `dashboardPage()`: CSS dark theme, stats cards, tabelas de capturas / networks / HTTP log. `settingsPage()` com todos os controles |
| **Portal pages** | `860–1010` | `portalIndex()` (Smart Portal + JS Inject + Evil Redirect), `posted()`, `clear()`, `otaPage()`, templates inline (Facebook, Instagram, Generic) |
| **Route registration** | `1011–1140` | `registerRoutes()`: 12+ rotas com auth gating, Evil Twin control, OTA handler com `Update` |
| **Setup + Loop** | `1144–1210` | Inicializacao (SPIFFS, NVS, Wi-Fi AP, DNS, rotas) e loop principal com deauth periodico |

<br>

### Templates HTML (`templates.h`)

```
templates.h  (168 linhas)
│
├── TPL_GOOGLE         Pagina de login Google Accounts
│   └── Form: email + password  ──►  POST /post
│
├── TPL_MICROSOFT      Pagina de login Microsoft / Outlook
│   └── Form: email + password  ──►  POST /post
│
├── TPL_AMAZON         Pagina de login Amazon
│   └── Form: email + password  ──►  POST /post
│
├── TPL_WINUPDATE      Tela de Windows Update (pede credencial corporativa)
│   └── Form: email + password  ──►  POST /post
│
└── TPL_CHROMEUPDATE   Tela de Chrome Update (pede credencial para atualizar)
    └── Form: email + password  ──►  POST /post

Todos usam R"PRTL(...)PRTL" (raw string literals do C++)
Templates inline no .ino: Facebook, Instagram, Generic Wi-Fi
```

<br>

---

## Fluxo de ataque (Evil Twin)

<div align="center">

```
                    FLUXO EVIL TWIN + CAPTIVE PORTAL
                    ════════════════════════════════

                   ┌─────────────┐
                   │  Operador   │
                   │  (Browser)  │
                   └──────┬──────┘
                          │ 1. Acessa /admin
                          │ 2. Clica "Scan"
                          │ 3. Escolhe rede-alvo
                          │ 4. Clica "Start Evil Twin"
                          ▼
                   ┌─────────────┐
                   │   ESP32     │
                   │  WROOM      │
                   │             │◄──── AP mode: clona SSID da rede-alvo
                   │  ┌───────┐  │◄──── DNS wildcard: * → 172.0.0.1
                   │  │ Deauth│  │◄──── Envia deauth frames a cada 1s
                   │  │ Burst │  │
                   │  └───────┘  │
                   └──────┬──────┘
                          │
            ┌─────────────┼─────────────┐
            │             │             │
            ▼             ▼             ▼
     ┌────────────┐ ┌──────────┐ ┌──────────┐
     │  Vitima 1  │ │ Vitima 2 │ │ Vitima 3 │
     │  (Phone)   │ │ (Laptop) │ │ (Tablet) │
     └─────┬──────┘ └────┬─────┘ └────┬─────┘
           │              │            │
           │  Desconectadas do AP real (deauth)
           │  Reconectam ao AP falso (mesmo SSID)
           │  Tentam navegar → DNS redireciona
           ▼              ▼            ▼
     ┌──────────────────────────────────────┐
     │        CAPTIVE PORTAL (172.0.0.1)    │
     │                                      │
     │   ┌────────────────────────────────┐ │
     │   │  Login page (Google/FB/etc.)   │ │
     │   │                                │ │
     │   │  [Email: _______________]      │ │
     │   │  [Senha: _______________]      │ │
     │   │  [        ENTRAR        ]      │ │
     │   └────────────────────────────────┘ │
     └──────────────────┬───────────────────┘
                        │
                        │  POST /post
                        ▼
     ┌──────────────────────────────────────┐
     │         CAPTURE PIPELINE             │
     │                                      │
     │  1. Salva em RAM (ring buffer x50)   │
     │  2. Persiste em SPIFFS (flash)       │
     │  3. Envia via Webhook (se ativo)     │
     │  4. LED pisca como feedback          │
     │  5. Vitima ve "Validando acesso..."  │
     └──────────────────────────────────────┘
```

</div>

<br>

### Deauth frame structure

```
Byte:  0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25
       ├──────────┤  ├─────────────────────┤  ├─────────────────────┤  ├─────────────────────┤  ├─────┤  ├─────┤
       Type/Subtype   DA (Destination)         SA (Source = AP)         BSSID (= AP)             Seq     Reason
       0xC0 0x00      FF:FF:FF:FF:FF:FF        Copiado do AP real      Copiado do AP real       ++      1,4,5,8
       (Deauth)       (Broadcast)                                                               (rotat) (rotat)
```

Reason codes usados: `1` (Unspecified), `4` (Disassoc due to inactivity), `5` (Disassoc AP full), `8` (Deauth leaving BSS)

<br>

---

## Estrutura do repositorio

```
portal-evil-esp32-wroom/
│
├── portal-evil/                    ◄── FIRMWARE PRINCIPAL
│   ├── portal-evil.ino             # Sketch unificado (1.210 linhas)
│   │   ├── Includes & config      # WiFi, WebServer, DNSServer, SPIFFS, Preferences, Update
│   │   ├── Data structures         # Ring buffers, scanner arrays, Evil Twin state
│   │   ├── Deauth engine           # sendDeauthBurst() — raw 802.11 frame injection
│   │   ├── Capture pipeline        # addCapture() — RAM + SPIFFS + Webhook + LED
│   │   ├── NVS persistence         # loadSettings() / saveSettings() — 15+ params
│   │   ├── Dashboard HTML          # Dark theme, stats, tables, settings form
│   │   ├── Portal pages            # Smart Portal, JS Inject, Evil Redirect, templates
│   │   ├── Route registration      # registerRoutes() — 12+ endpoints
│   │   └── Setup + Loop            # Inicializacao e loop principal
│   │
│   └── templates.h                 # Templates HTML dos portais (168 linhas)
│       ├── TPL_GOOGLE              # Login Google Accounts
│       ├── TPL_MICROSOFT           # Login Microsoft / Outlook
│       ├── TPL_AMAZON              # Login Amazon
│       ├── TPL_WINUPDATE           # Windows Update (credencial corporativa)
│       └── TPL_CHROMEUPDATE        # Chrome Update (credencial para atualizar)
│
├── captive-portal/                 ◄── LEGADO (referencia)
│   └── captive-portal.ino          # Portal cativo basico (Facebook hardcoded)
│
├── NetworkDeAuth/                  ◄── LEGADO (referencia)
│   └── NetworkDeAuth.ino           # Deauth + Evil Twin separado
│
├── .gitignore
├── LICENSE                         # MIT License
└── README.md                       # Este arquivo
```

<br>

---

## Mapa de rotas HTTP

<div align="center">

```
                           ┌─────────────────┐
                           │   WebServer :80  │
                           └────────┬────────┘
                                    │
                 ┌──────────────────┼──────────────────┐
                 │                  │                   │
          VITIMA (sem auth)    OPERADOR (auth)    API (auth)
                 │                  │                   │
            ┌────┴────┐    ┌───────┴───────┐     ┌────┴────┐
            │  /      │    │  /admin       │     │/api/    │
            │  /post  │    │  /settings    │     │ status  │
            │  /*     │    │  /scan        │     └─────────┘
            │  /face  │    │  /twin        │
            │  book   │    │  /clear       │
            └─────────┘    │  /ota         │
                           │  /export.csv  │
                           │  /export.json │
                           └───────────────┘
```

</div>

| Rota | Metodo | Auth | Descricao |
|---|---|---|---|
| `/` | GET | - | Portal cativo (template selecionado / Smart Portal) |
| `/post` | POST | - | Recebe credenciais das vitimas |
| `/facebook` | GET | - | Template Facebook direto |
| `/*` (404) | GET | - | Catch-all: log HTTP + portal ou Evil Redirect |
| `/admin` | GET | Basic | Dashboard principal com stats e tabelas |
| `/settings` | GET/POST | Basic | Pagina de configuracao (15+ parametros) |
| `/scan` | GET | Basic | Dispara scan Wi-Fi, redireciona para `/admin` |
| `/twin` | POST | Basic | Controle do Evil Twin (`action=start/stop`) |
| `/clear` | GET | Basic | Limpa todas as capturas (RAM + SPIFFS) |
| `/ota` | GET/POST | Basic | Upload de firmware `.bin` via browser |
| `/export.csv` | GET | Basic | Download das capturas em CSV |
| `/export.json` | GET | Basic | Download das capturas em JSON |
| `/api/status` | GET | Basic | Metricas JSON (capturas, uptime, clientes, Evil Twin) |

<br>

---

## Pre-requisitos

<table>
<tr>
<td width="140"><b>Hardware</b></td>
<td>

Placa **ESP32-WROOM** (ou qualquer ESP32 com Wi-Fi) -- **sua**, usada exclusivamente em laboratorio fechado. Nao funciona com ESP8266 (requer `esp_wifi_80211_tx()`).

</td>
</tr>
<tr>
<td><b>Software</b></td>
<td>

**Arduino IDE 2.x** com o core [ESP32 by Espressif](https://github.com/espressif/arduino-esp32) instalado, ou **PlatformIO**.

</td>
</tr>
<tr>
<td><b>Bibliotecas</b></td>
<td>

**Nenhuma externa** -- usa apenas bibliotecas do core ESP32:

```
WiFi.h  ·  esp_wifi.h  ·  DNSServer.h  ·  WebServer.h
Preferences.h  ·  SPIFFS.h  ·  Update.h  ·  HTTPClient.h  ·  WiFiClientSecure.h
```

</td>
</tr>
<tr>
<td><b>Board config</b></td>
<td>

```
Board:          ESP32 Dev Module
Flash Size:     4MB (ou sua variante)
Partition:      Default 4MB with spiffs
Upload Speed:   115200 (ou 921600)
```

</td>
</tr>
</table>

<br>

---

## Instalacao rapida

```
 PASSO 1          PASSO 2            PASSO 3           PASSO 4
┌──────────┐    ┌──────────────┐   ┌──────────────┐  ┌──────────────┐
│  Abrir   │    │  Selecionar  │   │  Compile &   │  │  Conectar    │
│  Arduino │───►│  ESP32 Dev   │──►│  Upload      │─►│  ao Wi-Fi    │
│  IDE     │    │  Module      │   │              │  │  "Wi-Fi      │
│          │    │              │   │              │  │   Gratis"    │
└──────────┘    └──────────────┘   └──────────────┘  └──────────────┘
```

1. Abra `portal-evil/portal-evil.ino` no Arduino IDE.
2. Selecione a placa **ESP32 Dev Module** (ou sua variante WROOM).
3. Selecione o partition scheme **"Default 4MB with spiffs"**.
4. Compile e faca upload.
5. Conecte-se ao Wi-Fi **"Wi-Fi Gratis"** (SSID padrao).
6. Acesse `http://172.0.0.1/admin` no navegador.
7. Login padrao: **`admin`** / **`admin123`**.

> [!TIP]
> Altere o usuario e senha do dashboard imediatamente em `/settings`.
> O SSID, template, webhook e todas as outras opcoes tambem sao configuraveis la.

<br>

---

## Configuracao via dashboard

### Parametros disponiveis em `/settings`

<table>
<thead>
<tr>
<th width="40" align="center">#</th>
<th width="180">Parametro</th>
<th width="130">Default</th>
<th>Descricao</th>
</tr>
</thead>
<tbody>
<tr><td align="center">1</td><td><b>SSID</b></td><td><code>Wi-Fi Gratis</code></td><td>Nome da rede Wi-Fi falsa (Access Point)</td></tr>
<tr><td align="center">2</td><td><b>Portal Template</b></td><td><code>Facebook</code></td><td>Template do captive portal (8 opcoes)</td></tr>
<tr><td align="center">3</td><td><b>Admin User</b></td><td><code>admin</code></td><td>Usuario para autenticacao do dashboard</td></tr>
<tr><td align="center">4</td><td><b>Admin Pass</b></td><td><code>admin123</code></td><td>Senha para autenticacao do dashboard</td></tr>
<tr><td align="center">5</td><td><b>Auth Enabled</b></td><td><code>true</code></td><td>Habilitar/desabilitar HTTP Basic Auth</td></tr>
<tr><td align="center">6</td><td><b>Auto Refresh</b></td><td><code>15s</code></td><td>Intervalo de refresh automatico do dashboard</td></tr>
<tr><td align="center">7</td><td><b>LED Blink</b></td><td><code>true</code></td><td>Piscar LED ao capturar credenciais</td></tr>
<tr><td align="center">8</td><td><b>MAC Randomize</b></td><td><code>false</code></td><td>Randomizar MAC a cada boot</td></tr>
<tr><td align="center">9</td><td><b>Smart Portal</b></td><td><code>false</code></td><td>Auto-detectar template pelo Host header</td></tr>
<tr><td align="center">10</td><td><b>JS Inject</b></td><td><code>false</code></td><td>Injetar script de captura em todas as paginas</td></tr>
<tr><td align="center">11</td><td><b>Evil Redirect</b></td><td><code>false</code></td><td>Redirecionar (302) todo trafego HTTP</td></tr>
<tr><td align="center">12</td><td><b>Redirect URL</b></td><td><code>(vazio)</code></td><td>URL de destino para Evil Redirect</td></tr>
<tr><td align="center">13</td><td><b>STA SSID</b></td><td><code>(vazio)</code></td><td>Rede Wi-Fi real para uplink (AP+STA mode)</td></tr>
<tr><td align="center">14</td><td><b>STA Password</b></td><td><code>(vazio)</code></td><td>Senha da rede para uplink</td></tr>
<tr><td align="center">15</td><td><b>Webhook URL</b></td><td><code>(vazio)</code></td><td>URL do webhook (Discord/Telegram/custom)</td></tr>
<tr><td align="center">16</td><td><b>Webhook Enabled</b></td><td><code>false</code></td><td>Ativar envio de capturas via webhook</td></tr>
</tbody>
</table>

> Todos os parametros sao persistidos em NVS (flash interna). Sobrevivem a reboots e atualizacoes OTA.

<br>

---

## Aviso legal e etico

<div align="center">

```
 ██████╗ █████╗ ██╗   ██╗████████╗███████╗██╗      █████╗ 
██╔════╝██╔══██╗██║   ██║╚══██╔══╝██╔════╝██║     ██╔══██╗
██║     ███████║██║   ██║   ██║   █████╗  ██║     ███████║
██║     ██╔══██║██║   ██║   ██║   ██╔══╝  ██║     ██╔══██║
╚██████╗██║  ██║╚██████╔╝   ██║   ███████╗███████╗██║  ██║
 ╚═════╝╚═╝  ╚═╝ ╚═════╝    ╚═╝   ╚══════╝╚══════╝╚═╝  ╚═╝
```

</div>

> [!CAUTION]
> **Operar estas tecnicas contra redes, dispositivos ou pessoas sem autorizacao e crime.**

No Brasil, dependendo da conduta, pode haver enquadramento em:

| Norma | Alcance |
|---|---|
| **Lei n 12.737/2012** (*"Carolina Dieckmann"*) | Invasao de dispositivo informatico e interceptacao de dados. |
| **Lei n 12.965/2014** (Marco Civil) | Protecao de dados e comunicacoes. |
| **Lei n 13.709/2018** (LGPD) | Tratamento indevido de dados pessoais. |
| **Codigo Penal** (art. 171, 266) | Estelionato e interrupcao de servico. |

O autor e os contribuidores **nao se responsabilizam** por qualquer uso indevido. Ao usar este
material, voce assume integralmente a responsabilidade legal por seus atos.

**Use somente em equipamentos e redes que voce possui, ou sob contrato/escopo de pentest
autorizado por escrito.**

<br>

---

## Como se defender dessas tecnicas

> A parte mais valiosa do estudo.

<details open>
<summary><b>Contra captive portals / evil twins</b></summary>

<br>

```
✗ Rede aberta pede login      →  SUSPEITO. Nunca informe senhas reais.
✗ HTTPS invalido no login      →  SUSPEITO. Verifique o certificado.
✗ Dominio estranho na URL      →  SUSPEITO. Compare com o dominio real.
✓ WPA2/WPA3 com certificado   →  SEGURO. Use sempre que possivel.
✓ VPN em redes publicas        →  SEGURO. Criptografa todo o trafego.
✓ WIDS/WIPS corporativo        →  SEGURO. Detecta rogue APs automaticamente.
```

- Desconfie de redes Wi-Fi abertas que pedem login; **nunca** informe senhas reais nelas.
- Prefira redes com **WPA2/WPA3** e verifique o certificado em portais corporativos.
- Use **VPN** em redes nao confiaveis.
- Em ambientes corporativos, faca *wireless monitoring* para detectar **rogue APs**
  (SSIDs duplicados, BSSIDs inesperados).

</details>

<details open>
<summary><b>Contra deauthentication (DoS)</b></summary>

<br>

```
┌─────────────────────────────────────────────────────┐
│  DEFESA CONTRA DEAUTH                               │
│                                                     │
│  802.11w (PMF)  ══════►  Frames gerenciais          │
│                          assinados e cifrados        │
│                                                     │
│  WPA3           ══════►  PMF obrigatorio             │
│                          (ja inclui 802.11w)         │
│                                                     │
│  IDS Wireless   ══════►  Detecta picos anormais de   │
│  (Kismet/nzyme)          deauth/disassoc frames      │
│                                                     │
│  Rede cabeada   ══════►  Imune a ataques wireless    │
│  (para servicos criticos)                            │
└─────────────────────────────────────────────────────┘
```

- Habilite **802.11w (Management Frame Protection / PMF)** no AP e nos clientes.
  O **WPA3 ja exige PMF**.
- Monitore picos anormais de quadros de *deauth*/*disassoc* com um IDS wireless
  (ex.: **Kismet**, **nzyme**).
- Prefira redes cabeadas para servicos criticos.

</details>

<br>

---

## Uso responsavel em laboratorio

```mermaid
flowchart LR
    A["🔒 Lab isolado\nso equipamentos seus"] --> B["📄 Pagina generica\nsem marcas"]
    B --> C["📝 Documentar\ncomo relatorio de pentest"]
    C --> D["🗑️ Apagar dados\ncoletados apos analise"]
```

<table>
<tr>
<td width="40" align="center"><b>1</b></td>
<td>Monte um <b>laboratorio isolado</b> -- AP e clientes <b>seus</b>, sem outras redes ou pessoas no alcance do radio.</td>
</tr>
<tr>
<td align="center"><b>2</b></td>
<td>Use <b>paginas genericas</b>, sem imitar marcas (selecione o template "Generic" em <code>/settings</code>).</td>
</tr>
<tr>
<td align="center"><b>3</b></td>
<td>Documente como um relatorio de pentest: objetivo, escopo, evidencias, mitigacao.</td>
</tr>
<tr>
<td align="center"><b>4</b></td>
<td><b>Apague</b> quaisquer dados coletados em teste apos a analise (use <code>/clear</code> no dashboard).</td>
</tr>
</table>

<br>

---

## Sketches legados

Os sketches originais sao mantidos como referencia historica:

| Sketch | Descricao | Status |
|---|---|---|
| `captive-portal/` | Portal cativo basico com pagina Facebook hardcoded. Sem persistencia, sem dashboard. | Substituido |
| `NetworkDeAuth/` | Deauth + Evil Twin com interface web separada. Sem templates, sem webhook. | Substituido |

O firmware unificado em `portal-evil/` substitui ambos com funcionalidades muito superiores.

<br>

---

## Comparacao: portal-evil vs VEXZORD

<table>
<thead>
<tr>
<th width="200">Feature</th>
<th width="130" align="center">portal-evil<br/>(ESP32-WROOM)</th>
<th width="130" align="center">VEXZORD<br/>(M5StickS3)</th>
<th>Notas</th>
</tr>
</thead>
<tbody>
<tr><td>Captive Portal</td><td align="center">✅</td><td align="center">✅</td><td>Mesma logica, mesmos templates</td></tr>
<tr><td>Evil Twin + Deauth</td><td align="center">✅</td><td align="center">✅</td><td>Mesmo deauth burst com reason rotate</td></tr>
<tr><td>Smart Portal</td><td align="center">✅</td><td align="center">✅</td><td>Auto-template por Host header</td></tr>
<tr><td>JS Form Inject</td><td align="center">✅</td><td align="center">✅</td><td>Captura silenciosa de formularios</td></tr>
<tr><td>Webhook Exfil</td><td align="center">✅</td><td align="center">✅</td><td>Discord / Telegram</td></tr>
<tr><td>OTA Update</td><td align="center">✅</td><td align="center">✅</td><td>Upload via browser</td></tr>
<tr><td>Dashboard Web</td><td align="center">✅</td><td align="center">✅</td><td>Controle total via browser</td></tr>
<tr><td>LCD / Display</td><td align="center">❌</td><td align="center">✅</td><td>ESP32-WROOM nao tem display</td></tr>
<tr><td>BLE Spam/Scan</td><td align="center">❌</td><td align="center">✅</td><td>ESP32-WROOM nao tem BLE 5.0 (S3 only)</td></tr>
<tr><td>USB HID / BadUSB</td><td align="center">❌</td><td align="center">✅</td><td>Requer USB-OTG nativo (S3 only)</td></tr>
<tr><td>IR Lab</td><td align="center">❌</td><td align="center">✅</td><td>M5StickS3 tem IR emitter</td></tr>
<tr><td>Pwnagotchi Detect</td><td align="center">❌</td><td align="center">✅</td><td>Requer BLE scan</td></tr>
</tbody>
</table>

<br>

---

## Licenca

Distribuido sob a **Licenca MIT** -- veja [`LICENSE`](LICENSE).

A licenca cobre o codigo; **nao** autoriza uso ilicito. As restricoes legais acima prevalecem
sobre qualquer permissao de uso do software.

<br>

---

<div align="center">

## Autor

```
██████╗  █████╗ ██████╗ ██╗  ██╗███╗   ██╗████████╗ ██████╗
██╔══██╗██╔══██╗██╔══██╗██║  ██║████╗  ██║╚══██╔══╝██╔════╝
██████╔╝███████║██████╔╝███████║██╔██╗ ██║   ██║   ██║     
██╔══██╗██╔══██║██╔═══╝ ██╔══██║██║╚██╗██║   ██║   ██║     
██║  ██║██║  ██║██║     ██║  ██║██║ ╚████║   ██║   ╚██████╗
╚═╝  ╚═╝╚═╝  ╚═╝╚═╝     ╚═╝  ╚═╝╚═╝  ╚═══╝   ╚═╝    ╚═════╝
```

**Raphael Marques**

[![GitHub](https://img.shields.io/badge/GitHub-raphntc-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/raphntc)

*Profissional de TI com foco em seguranca da informacao e red teaming.*

<br>

Baseado no [VEXZORD-M5STICK-S3](https://github.com/raphntc/VEXZORD-M5STICK-S3).

Contribuicoes que melhorem o valor **educacional e defensivo** do projeto sao bem-vindas.

<br>

**[⬆ Voltar ao topo](#)**

</div>
