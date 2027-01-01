# 2. Qt and WebSocket work on the PC and in the browser

Status: proposed in pull request 1. Confirms D1 and D2 (docs/design.md, section 2).

**Question:** can a Windows program and a browser page, built from the same C++ code, both talk to one host?

**Answer: yes** (2027-01-01, pull request 2, Qt 6.8.3, on GitHub's computers):

| Client | Says hello | Gets the answer | Confirms |
|---|---|---|---|
| Windows program | yes | yes | yes |
| Page in Chrome | yes | yes | yes |

So we don't need plan B (a web page on top of a C++ core).

**What we learned**
- A page with an almost empty window is about 18 MB. Fine for friends, slow on a bad mobile connection the first time.
- Browsers only allow unencrypted connections from unencrypted pages. When M4 adds encryption, page and host need it at the same time.

**Not tested:** two different computers, players at home, phones, browsers other than Chrome, encryption. All but phones belong to M4.
