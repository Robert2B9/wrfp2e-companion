# Connection test (throwaway)

Question: can a Windows program **and** a browser page, built from the same C++ code, both talk to a host over WebSocket? If not, decisions D1 and D2 are reopened (docs/design.md).

- `host`: accepts connections and answers a greeting.
- `client`: says hello, and confirms when the answer comes back. Same source for PC and browser.

The checks on the pull request run both. Nothing here is encrypted, and none of this code goes into the app.
