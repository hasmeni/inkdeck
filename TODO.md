# To do

Open work on Inkdeck, roughly in order. What each release changed is in [CHANGELOG.md](CHANGELOG.md); design notes
are in [DEVELOPMENT_NOTES.md](DEVELOPMENT_NOTES.md).

## Must do

- [ ] **Welcome page once per device, not per card.** Remember that it was read in the device's own flash (ESP32
      NVS, a capability of its own behind `src/hal/`, since screens may not touch the hardware), so a new or freshly
      formatted card does not bring it back. Keep the card marker `/config/welcome.done` as well, so it still works
      on a device whose flash was erased. Still show it at every start **without a readable card**, beginning with
      the card advice. A full erase of the flash (the web flasher's "erase first") brings it back once: say so in the
      notes.

## Fixes and loose ends

- [ ] **Confirm a keyboard key wakes the device** from switch-off (the side button works).
- [ ] **SD card inserted while running** is not noticed: the card is only looked for at start-up.
- [ ] **Host tests** (`pio test -e native`) and the simulator scenarios are not run for Inkdeck's changes; the home
      screen's reference pictures are out of date because of the new tiles. Bring them up to date, then put them back
      into `.github/workflows/ci.yml` (and `pages.yml` back on push).
- [ ] The project folder on the PC is still named `Draftling-PhoneOS-TDeckMax`; rename it when nothing is open in it
      (the web flasher's `make_zip.ps1` looks for it by that name).
- [ ] One version setting for the release script, the web flasher's manifests and its pages.

## Writing

- [ ] Word count and a daily goal in the editor header, with a streak.
- [ ] Journal: one key opens today's entry.
- [ ] Templates for new documents from `/templates`.
- [ ] Search across all documents.
- [ ] Undo; rename and delete documents on the device.
- [ ] Task lists: `- [ ]` checkboxes, a Tasks tile, dated tasks in the Agenda.
- [ ] Wiki links `[[note]]` and `#tags`.
- [ ] Quick capture into `/inbox.md`; text shortcuts (`;date`, own abbreviations).
- [ ] Typewriter mode; focus mode; a writing timer.
- [ ] Warning when the device and the web page edit the same document.
- [ ] Document stats; export as HTML, one Markdown file or EPUB from the web page; spell check from a word list.
- [ ] Fountain formatting; Git sync (from Draftling).

## Reading

- [ ] **PDF to EPUB in the web page**: a Convert button in the PDF preview. PDF.js (already in the firmware) reads the
      text with positions and sizes; the browser rebuilds paragraphs (joins lines and hyphenated words), headings
      (larger or bold text), chapters (the PDF's outline, else headings, else every 10 pages), drops repeated
      headers, footers and page numbers, packs an EPUB with a contents list, title and author, and saves it to
      `/books` (and offers a download). About 20 KB of page code, no firmware change. Limits: scanned PDFs have no
      text; two-column layouts, tables and footnotes come out rough; pictures left out at first.
- [ ] Later: page pictures of a PDF for scans and diagrams (a page-picture book and a viewer on the device).
- [ ] Line spacing and margins in the reader; pictures in books.
- [ ] Bookmarks and highlights, saved as Markdown; reading stats.
- [ ] Read later (save a web article to `/books` from the web page); an offline dictionary (check CrossPoint's licence
      first); OPDS book downloads (Calibre); flashcards with spaced repetition.

## Device

- [ ] Wi-Fi setup screen on the device: scan, pick a network, type the password.
- [ ] Weather (Open-Meteo) next to the agenda; today's agenda on the sleep screen (under the logo; it shows the day
      the device went to sleep); agenda alerts (vibrate before an event); calendar sync from `.ics` links.
- [ ] PIN lock; an encrypted private folder; a sleep timer setting; an inverted (night) screen; a keyboard help page.
- [ ] A Bluetooth keyboard; USB drive mode for the SD card.

## Web page and sharing

- [ ] Drag-and-drop upload; a live copy of the device's screen; search across all documents.
- [ ] Download a whole project as a ZIP; WebDAV; a backup to a NAS; send a document by email; a note as SMS.

## Web flasher (max.mcore.one)

- [ ] SEO: a description, canonical address and link-preview tags on each page, `robots.txt`, `sitemap.xml`, a
      favicon and a preview image, structured data, a 301 from `draftling.html` in `nginx.conf`.

## Bigger projects

- [ ] Audiobooks and dictation; small e-ink games (not InkBoy, whose fast refresh may harm the panel); LoRa notes
      (decision D-1).

## Not to do

- Updates over Wi-Fi (D-18: the page is unencrypted; an update file on the card is the safer way).
- SMS features beyond the phone tiles (the modem lacks the main US bands).

## Done in 0.1.2 (verified on the device, 2026-12-12)

- [x] Fewer full refreshes while typing; keyboard backlight with the Light tile; reader text size (F).
- [x] Earlier versions in `/old`; trash on the web page; QR codes on the Wi-Fi screen; outline in the editor.
- [x] Swipes, and the hints for them; the F hint; pointers to the web page; the welcome page; "no web password yet";
      a changed password shown at once.
- [x] GitHub checks are Inkdeck's own.

## Done earlier

- [x] 0.1.1: voice memos (the two I2S data pins were swapped; LilyGO's macros are named the wrong way round).
- [x] 0.1.0: the name Inkdeck and its logo; the repository at `https://github.com/hasmeni/inkdeck`.
