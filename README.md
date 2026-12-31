<p align="center"><img src="screenshots/logo.png" alt="Playwright MCP 2026 logo" width="96"></p>
<h1 align="center">Playwright MCP 2026</h1>
<p align="center">Microsoft's Model Context Protocol server that lets an LLM drive a real browser through accessibility snapshots instead of screenshots</p>
<p align="center"><b>Playwright MCP 2026 0.0.88 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-0.0.88-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cv/download_playwright-mcp-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Playwright MCP is a Model Context Protocol server from Microsoft's Playwright team that gives a language model control over a real browser. Instead of feeding the model screenshots and asking it to guess pixel coordinates, the server reads Playwright's accessibility tree and returns a structured snapshot of the page: roles, names, states and refs. The model clicks by ref, so actions are deterministic and no vision model is required. The repository at github.com/microsoft/playwright-mcp had 41,686 stars and 3,714 forks on 30 December 2026, was last pushed on 28 December 2026, and is licensed Apache-2.0. The npm package @playwright/mcp sits at version 0.0.88, published 17 December 2026, with 8,707,213 downloads in the week of 23 to 29 December 2026.

The name is literal: this is the MCP interface to Playwright. The project also ships a separate Playwright CLI with SKILLS for coding agents that prefer command line calls over MCP, and the README is candid about when each one fits. MCP wins when an agent needs persistent browser state, repeated introspection and long running sessions, which is the case for exploratory automation, self-healing tests and multi-step workflows on a site that requires a login.

The server ships 72 browser_* tools in the default build and more behind opt-in capability flags: vision for coordinate-based mouse actions, pdf, devtools, config and network. It runs on Node.js 20 or newer on Windows, macOS and Linux, starts with one npx command, and drops into any MCP client: VS Code with Copilot, Cursor, Windsurf, Claude Code, Claude Desktop, Codex CLI, Cline, Goose, Gemini CLI, LM Studio, Kiro and Grok. This page covers installing it on Windows with Node.js, the configuration that matters, two screenshots of the repository, and a short FAQ.

## Screenshots

![GitHub repository page for microsoft/playwright-mcp showing the file tree on the main branch and the Microsoft organization header](screenshots/playwright-mcp-2026-1.jpg)

![README section of the Playwright MCP repository: description of the MCP server, the Playwright MCP vs Playwright CLI comparison, key features and requirements](screenshots/playwright-mcp-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cv/download_playwright-mcp-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Accessibility snapshots instead of screenshots:** browser_snapshot returns the page as a structured tree with roles, names, values and element refs. The model picks a ref and calls browser_click with it, which removes coordinate guessing and makes the same instruction produce the same click twice. The README calls this out as the core design choice: fast, lightweight, LLM-friendly, no vision model required.
- **72 browser tools in the default build:** Navigation and tab control, clicking, dragging, typing, form filling, file uploads, select menus, keyboard presses, dialogs, hover, resize, waits, evaluate, console messages, network requests, cookies, localStorage and sessionStorage, PDF export, tracing, video recording, annotations and verifications. A few examples from the list: browser_navigate, browser_snapshot, browser_fill_form, browser_tabs, browser_network_requests, browser_cookie_list, browser_pdf_save, browser_start_tracing, browser_verify_text_visible.
- **Browser channels:** The --browser flag takes chrome, msedge, firefox or webkit. Edge and Chrome work with the copy already installed, which saves the browser download and keeps the profile that has the user's logins. A specific executable can be given with --executable-path, and a Chromium install can be emulated as a device with --device or --mobile.
- **Persistent, isolated or attached profiles:** By default the server keeps a persistent profile per workspace, stored on Windows under %LOCALAPPDATA%\ms-playwright-mcp\mcp-{channel}-{workspace-hash}. The --isolated flag keeps the profile in memory and drops it when the browser closes. With --extension the server connects to an existing Edge or Chrome window through the Playwright Extension and works inside tabs the user already logged into.
- **Network mocking and inspection:** browser_route can mock, abort or modify responses for a URL pattern, with browser_route_list and browser_unroute to manage the rules. browser_network_requests and browser_network_request show what the page actually called, with the values that matter redacted by default; --redact-url-params adds query parameters to the redaction list, and --secrets points to a dotenv file of values that must never appear in tool output.
- **Console, tracing and video:** browser_console_messages pulls console output at error, warning, info or debug level, configurable with --console-level. browser_start_tracing and browser_stop_tracing produce a Playwright trace, while browser_start_video and browser_stop_video record a run with optional chapter markers and hidden action overlays.
- **Capability flags:** Some tool groups stay off until asked for: --caps vision adds coordinate mouse tools such as browser_mouse_click_xy and browser_mouse_move_xy for pages that defeat the accessibility tree, --caps pdf enables browser_pdf_save, --caps devtools adds Chrome DevTools helpers, --caps network turns on browser_route and network state, and --caps config enables browser_get_config, which prints the resolved settings after CLI flags, environment variables and the config file are merged.
- **Verification tools for self-healing tests:** browser_verify_element_visible, browser_verify_text_visible, browser_verify_list_visible, browser_verify_value and browser_generate_locator let an agent assert on what it sees and turn a passing step into a Playwright locator it can paste into a test file.
- **Configuration file and environment variables:** Every option can be set three ways: a CLI flag in the args array, an environment variable named PLAYWRIGHT_MCP_*, or a JSON config file passed with --config. That covers timeouts (--timeout-action 5000, --timeout-navigation 60000, --timeout-settle 500), the viewport (--viewport-size 1280x720), the user agent, proxy bypass, codegen language for typescript, python, java or csharp, and the image response mode.
- **HTTP transport and Docker:** For a headed browser on a machine without a display, or for IDE worker processes, the server can listen on a port: npx @playwright/mcp@latest --port 8931, then point the client at http://localhost:8931/mcp. A container image lives at mcr.microsoft.com/playwright/mcp, headless Chromium only, and --host 0.0.0.0 opens it to other machines.
- **WebMCP bridge:** The server collects tools that a page registers through the WebMCP API and offers them to the model alongside its own. The behaviour can be turned off with --no-webmcp when a site's own tools should stay out of the context.
- **Security model is written down:** The README states plainly that Playwright MCP is not a security boundary and links the MCP security best practices guide plus SECURITY_MODEL.md, which lists the reports closed as by design. Practical controls include --allowed-hosts for the HTTP transport, --allowed-origins and --blocked-origins for requests, --allow-unrestricted-file-access off by default so the browser cannot read outside the workspace root, and --sandbox.

## What's new in 0.0.88

- **Accessibility snapshots instead of screenshots**
- **72 browser tools in the default build**
- **Browser channels**
- **Persistent, isolated or attached profiles**

## How to install

1. Install Node.js 20 or newer for Windows from nodejs.org, open a new terminal and check both commands answer: node --version and npx --version.
2. Add the server to the client. Standard JSON for most clients: command npx, args ["@playwright/mcp@latest"] under mcpServers.playwright. Claude Code: claude mcp add playwright npx @playwright/mcp@latest. Codex: codex mcp add playwright npx "@playwright/mcp@latest". VS Code: code --add-mcp '{"name":"playwright","command":"npx","args":["@playwright/mcp@latest"]}'.
3. Install the browser binaries if the server should use Playwright's own Chromium: npx playwright install chromium. To use the browsers already on the machine instead, pass --browser chrome or --browser msedge in the args list and skip this step.
4. Restart the client or reload the MCP server list. The first npx run downloads @playwright/mcp 0.0.88 from the registry, so it needs network access for a few seconds.
5. Ask the agent to open a page, for example: navigate to https://playwright.dev and take a snapshot. Then ask it to click a link by its ref, and check the same ref stays stable if you repeat the step.
6. For a logged-in site, pick a profile mode. Default keeps a persistent profile per workspace, --isolated wipes state after each run, and --extension connects to an existing Edge or Chrome tab through the Playwright Extension.
7. For a machine without a display or a shared setup, run the server standalone: npx @playwright/mcp@latest --port 8931 and set the client config to the url http://localhost:8931/mcp.
8. Tune the run with flags or a config file: --viewport-size 1280x720, --headless, --caps vision, --proxy-server http://host:3128, --allowed-origins for trusted sites. Check the effective settings with browser_get_config when --caps config is on.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 and Windows 11 x64; the package also runs on Windows on ARM, macOS and Linux | Windows 11 x64 |
| Runtime | Node.js 20 or newer, plus npx; the server is a Node package, not a native executable | Node.js 22 LTS or 24 LTS |
| Browser | Chrome, Microsoft Edge, Firefox or WebKit via the --browser flag; Playwright can download its own Chromium build, or the server can attach to an installed browser with --browser chrome or --browser msedge | Installed Chrome or Edge with --browser chrome / --browser msedge |
| MCP client | VS Code with Copilot, Cursor, Windsurf, Claude Code, Claude Desktop, Codex CLI, Cline, Goose, Gemini CLI, LM Studio, Kiro, Grok, Junie or any other stdio MCP client | VS Code, Claude Code or Codex CLI |
| Memory (RAM) | 4 GB is enough for the server process plus one browser tab | 8 GB or more, since the browser and the IDE share the machine |
| Disk Space | About 300 MB for the browser binaries Playwright downloads; the npm package itself is a few megabytes | 1 GB free |
| Network | Needed for npx to fetch the package the first time and for the pages the agent visits; a proxy can be set with --proxy-server | Direct connection or an HTTP/SOCKS proxy for the browser |

## Compatibility

- npm @playwright/mcp 0.0.88, published 17 December 2026; 8,707,213 downloads in the week of 23 to 29 December 2026 and 50,654,763 in the month to 29 December 2026
- 41,686 stars, 3,714 forks, 154 watchers on 30 December 2026; repository pushed 28 December 2026
- License Apache-2.0, Microsoft; repository created 21 March 2025, written in TypeScript, default branch main
- Requires Node.js 20 or newer; the package exposes the playwright-mcp binary plus a CLI entry point
- Dependencies resolve to playwright and playwright-core; browsers are installed separately
- 72 browser_* tools in the default build; extra groups behind --caps vision, pdf, devtools, config and network
- Transports: stdio for desktop clients, HTTP on --port (default example 8931) for shared or headless setups, Docker image mcr.microsoft.com/playwright/mcp with headless Chromium
- Windows profile path: %LOCALAPPDATA%\ms-playwright-mcp\mcp-{channel}-{workspace-hash}; overridable with --user-data-dir
- Browsers: chrome, msedge, firefox, webkit; device emulation through --device or --mobile
- Options and defaults are documented in the repository README and generated from the CLI help by update-readme.js
- Security: not a security boundary; SECURITY_MODEL.md lists reports closed as by design; file access is limited to workspace roots unless --allow-unrestricted-file-access is passed
- Related project: Playwright CLI with SKILLS at github.com/microsoft/playwright-cli for token-efficient coding agent workflows

## FAQ

<details>
<summary>Is Playwright MCP free?</summary>

Yes. The server is Apache-2.0 licensed, published on npm as @playwright/mcp by Microsoft, and costs nothing. The browser it drives and the model behind the client are separate; a local model or a self-hosted browser keeps the setup free.

</details>

<details>
<summary>Do I need Node.js on Windows?</summary>

Yes. The server is a Node package started with npx, so Node.js 20 or newer has to be installed. There is no MSI or EXE installer; Docker is the alternative for a containerised run.

</details>

<details>
<summary>Does it need a vision model?</summary>

No. The default mode works on Playwright's accessibility tree, which is text the model can read directly. Screenshots are available through browser_take_screenshot, and --caps vision adds coordinate-based mouse tools for the cases where the tree is not enough.

</details>

<details>
<summary>Which clients can use it?</summary>

Any MCP client that can start a stdio or HTTP server. The README has copy-paste steps for VS Code with Copilot, Cursor, Windsurf, Claude Code, Claude Desktop, Codex CLI, Amp, Cline, Goose, Gemini CLI, LM Studio, Kiro, Grok, Junie and Qodo Gen, and a generic JSON config covers the rest.

</details>

<details>
<summary>How do I use my own logged-in browser?</summary>

Install the Playwright Extension for Edge or Chrome, start the server with --extension, and pick the tab the agent should work in. The session keeps your cookies and logins. --session-name, --session-color and --close-tabs-on-disconnect tune the tab group, and --background stops the window from taking focus.

</details>

<details>
<summary>Where is the browser profile stored?</summary>

On Windows under %LOCALAPPDATA%\ms-playwright-mcp\mcp-{channel}-{workspace-hash}, so every workspace gets its own profile. Move it with --user-data-dir, start fresh every time with --isolated, or load saved cookies with --storage-state.

</details>

<details>
<summary>Can two clients share one server?</summary>

Yes, over HTTP: start with --port 8931 and point both clients at http://localhost:8931/mcp. --shared-browser-context makes every HTTP client share one browser context. In stdio mode each client launches its own server, so the persistent profile should not be shared by two clients working in the same directory.

</details>

<details>
<summary>Why do some tools not appear?</summary>

Several groups are opt-in. --caps vision adds mouse and screenshot based tools, --caps pdf adds browser_pdf_save, --caps devtools adds Chrome DevTools helpers, --caps network adds route mocking and offline mode, and --caps config adds browser_get_config. Without them the tool list stays smaller and the context stays cheaper.

</details>

<details>
<summary>How do I mock an API or block requests?</summary>

Use --caps network and then browser_route with a URL pattern and either a mock response, an abort or a modification. browser_route_list shows active rules and browser_unroute removes them. For a trusted site policy, --allowed-origins and --blocked-origins set the browser-level allow and block lists.

</details>

<details>
<summary>Is it safe to point at a production site?</summary>

The project says outright that the server is not a security boundary. Keep --allow-unrestricted-file-access off, keep the default host check or set --allowed-hosts, pass secrets through --secrets so they are redacted from tool output, and prefer a dedicated profile or --isolated for sites that should not be touched by a shared login.

</details>

<details>
<summary>What is the difference between Playwright MCP and Playwright CLI?</summary>

Both are interfaces to the same automation engine. MCP loads tool schemas and accessibility trees into the model context, which suits persistent sessions, exploration and self-healing tests. The CLI with SKILLS sends short commands instead, which the README recommends for high-throughput coding agents working in large codebases.

</details>

<details>
<summary>Where did the screenshots come from?</summary>

Both were captured on 30 December 2026 at 1440 by 900 in a Chromium window: the repository page at github.com/microsoft/playwright-mcp, and the same page scrolled to the README section with the project description, key features and requirements.

</details>

<details>
<summary>Where can I download Playwright MCP 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Playwright MCP 2026 0.0.88 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: playwright mcp 2026 free download, playwright mcp 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cv/download_playwright-mcp-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 Microsoft Corporation.
