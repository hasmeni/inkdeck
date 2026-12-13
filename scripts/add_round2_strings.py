#!/usr/bin/env python3
"""One-off (Inkdeck, round 2): the words of the outline, the QR codes and the trash. Device catalogs (lang/*.toml)
after `key.create`, the page's catalogs (lang/web/*.toml) after `web.files.unused-32`. A key that is there is
replaced. Running it again changes nothing."""
import os

from add_web_strings import ROOT, upsert

DEVICE = {
    "en": {
        "editor.outline": "Headings",
        "editor.no-headings": "No headings in this document. A heading is a line that starts with # and a space.",
        "wifi.qr-title": "QR codes",
        "wifi.qr-join": "Join {ssid}",
        "wifi.qr-page": "Open the page",
        "wifi.qr-off": "Switch on the access point or the home network first; the codes need an address.",
        "wifi.qr-hint": "Q or a tap here: QR codes",
        "wifi.is-off": "Wi-Fi is off. Switch it on to use the web page from a phone or computer: files, writing, books, previews and settings.",
        "wifi.more": "More options: open the page below in a browser.",
        "writer.web-tip": "More on the web page: write from a phone or computer, upload and manage files (Wi-Fi tile).",
        "reader.size-hint": "F: text size",
        "reader.size-tip": "In a book, press F to change the text size.",
        "hint.swipe": "Swipe up or down to scroll",
        "hint.pages": "Swipe or tap the sides to turn pages",
        "wifi.no-web-password": "Web page password: none yet. Put in a FAT32 card and restart.",
        "welcome.title": "Welcome to Inkdeck",
        "welcome.no-card": "No readable SD card was found. Switch the device off, unplug it, put in a microSD card and switch it on again.",
        "welcome.card": "Inkdeck keeps everything on a microSD card formatted FAT32 (not exFAT). Put the card in only while the device is off and unplugged. If a card cannot be read, the Write tile offers to format it; that erases it.",
        "welcome.wifi": "The Wi-Fi tile (page 2 of the home screen) starts the hotspot inkdeck. Its screen shows the hotspot password and the web page password. Open the page on a phone or computer to write, upload books and files, preview PDFs and change settings.",
        "welcome.tiles": "Write: your documents. Books: EPUB and text, F changes the text size. Agenda: your calendars. Swipe to scroll. Close: start.",
    },
    "de": {
        "editor.outline": "Überschriften",
        "editor.no-headings": "Keine Überschriften in diesem Dokument. Eine Überschrift ist eine Zeile, die mit # und einem Leerzeichen beginnt.",
        "wifi.qr-title": "QR-Codes",
        "wifi.qr-join": "{ssid} beitreten",
        "wifi.qr-page": "Seite öffnen",
        "wifi.qr-off": "Zuerst den Zugangspunkt oder das Heimnetz einschalten; die Codes brauchen eine Adresse.",
        "wifi.qr-hint": "Q oder hier tippen: QR-Codes",
        "wifi.is-off": "WLAN ist aus. Eingeschaltet geht die Webseite vom Handy oder Computer: Dateien, Schreiben, Bücher, Vorschauen und Einstellungen.",
        "wifi.more": "Mehr Möglichkeiten: die Seite unten im Browser öffnen.",
        "writer.web-tip": "Mehr auf der Webseite: vom Handy oder Computer schreiben, Dateien hochladen und verwalten (Kachel WLAN).",
        "reader.size-hint": "F: Schriftgröße",
        "reader.size-tip": "Im Buch ändert F die Schriftgröße.",
        "hint.swipe": "Zum Blättern nach oben oder unten wischen",
        "hint.pages": "Wischen oder seitlich tippen zum Umblättern",
        "wifi.no-web-password": "Seitenpasswort: noch keins. FAT32-Karte einlegen und neu starten.",
        "welcome.title": "Willkommen bei Inkdeck",
        "welcome.no-card": "Keine lesbare SD-Karte gefunden. Gerät ausschalten, Kabel abziehen, eine microSD-Karte einlegen und wieder einschalten.",
        "welcome.card": "Inkdeck speichert alles auf einer microSD-Karte mit FAT32 (nicht exFAT). Die Karte nur einlegen, wenn das Gerät aus ist und kein Kabel steckt. Eine unlesbare Karte bietet die Kachel Schreiben zum Formatieren an; das löscht sie.",
        "welcome.wifi": "Die Kachel WLAN (Seite 2 des Startbildschirms) startet den Hotspot inkdeck. Dort stehen das Hotspot-Passwort und das Seitenpasswort. Die Seite auf Handy oder Computer öffnen, um zu schreiben, Bücher und Dateien hochzuladen, PDFs anzusehen und Einstellungen zu ändern.",
        "welcome.tiles": "Schreiben: deine Dokumente. Bücher: EPUB und Text, F ändert die Schriftgröße. Termine: deine Kalender. Wischen zum Blättern. Schließen: los geht's.",
    },
    "fr": {
        "editor.outline": "Titres",
        "editor.no-headings": "Aucun titre dans ce document. Un titre est une ligne qui commence par # et une espace.",
        "wifi.qr-title": "Codes QR",
        "wifi.qr-join": "Rejoindre {ssid}",
        "wifi.qr-page": "Ouvrir la page",
        "wifi.qr-off": "Allumez d'abord le point d'accès ou le réseau domestique ; les codes ont besoin d'une adresse.",
        "wifi.qr-hint": "Q ou toucher ici : codes QR",
        "wifi.is-off": "Le Wi-Fi est éteint. Allumé, la page web s'ouvre depuis un téléphone ou un ordinateur : fichiers, écriture, livres, aperçus et réglages.",
        "wifi.more": "Plus d'options : ouvrez la page ci-dessous dans un navigateur.",
        "writer.web-tip": "Plus sur la page web : écrire depuis un téléphone ou un ordinateur, envoyer et gérer les fichiers (tuile Wi-Fi).",
        "reader.size-hint": "F : taille du texte",
        "reader.size-tip": "Dans un livre, F change la taille du texte.",
        "hint.swipe": "Glissez vers le haut ou le bas pour défiler",
        "hint.pages": "Glissez ou touchez un côté pour tourner",
        "wifi.no-web-password": "Mot de passe de la page : aucun. Insérez une carte FAT32 et redémarrez.",
        "welcome.title": "Bienvenue dans Inkdeck",
        "welcome.no-card": "Aucune carte SD lisible. Éteignez l'appareil, débranchez-le, insérez une carte microSD et rallumez-le.",
        "welcome.card": "Inkdeck garde tout sur une carte microSD formatée en FAT32 (pas exFAT). N'insérez la carte que lorsque l'appareil est éteint et débranché. Si une carte est illisible, la tuile Écrire propose de la formater ; cela l'efface.",
        "welcome.wifi": "La tuile Wi-Fi (page 2 de l'accueil) lance le point d'accès inkdeck. Son écran montre le mot de passe du point d'accès et celui de la page web. Ouvrez la page sur un téléphone ou un ordinateur pour écrire, envoyer des livres et des fichiers, voir des PDF et changer les réglages.",
        "welcome.tiles": "Écrire : vos documents. Livres : EPUB et texte, F change la taille du texte. Agenda : vos calendriers. Glissez pour défiler. Fermer : commencer.",
    },
    "cs": {
        "editor.outline": "Nadpisy",
        "editor.no-headings": "V tomto dokumentu nejsou nadpisy. Nadpis je řádek, který začíná znakem # a mezerou.",
        "wifi.qr-title": "QR kódy",
        "wifi.qr-join": "Připojit k {ssid}",
        "wifi.qr-page": "Otevřít stránku",
        "wifi.qr-off": "Nejprve zapněte přístupový bod nebo domácí síť; kódy potřebují adresu.",
        "wifi.qr-hint": "Q nebo klepnutí sem: QR kódy",
        "wifi.is-off": "Wi-Fi je vypnuté. Zapnuté umožní webovou stránku z telefonu nebo počítače: soubory, psaní, knihy, náhledy a nastavení.",
        "wifi.more": "Další možnosti: otevřete stránku níže v prohlížeči.",
        "writer.web-tip": "Více na webové stránce: psaní z telefonu nebo počítače, nahrávání a správa souborů (dlaždice Wi-Fi).",
        "reader.size-hint": "F: velikost písma",
        "reader.size-tip": "V knize mění F velikost písma.",
        "hint.swipe": "Posouvejte přejetím nahoru nebo dolů",
        "hint.pages": "Listujte přejetím nebo klepnutím na okraj",
        "wifi.no-web-password": "Heslo stránky: zatím žádné. Vložte kartu FAT32 a restartujte.",
        "welcome.title": "Vítejte v Inkdecku",
        "welcome.no-card": "Nebyla nalezena čitelná karta SD. Vypněte zařízení, odpojte kabel, vložte kartu microSD a znovu zapněte.",
        "welcome.card": "Inkdeck ukládá vše na kartu microSD naformátovanou na FAT32 (ne exFAT). Kartu vkládejte jen do vypnutého zařízení bez kabelu. Nečitelnou kartu nabídne dlaždice Psát naformátovat; tím se smaže.",
        "welcome.wifi": "Dlaždice Wi-Fi (strana 2 domovské obrazovky) spustí hotspot inkdeck. Ukazuje heslo hotspotu i heslo webové stránky. Otevřete stránku v telefonu nebo počítači a pište, nahrávejte knihy a soubory, prohlížejte PDF a měňte nastavení.",
        "welcome.tiles": "Psát: vaše dokumenty. Knihy: EPUB a text, F mění velikost písma. Diář: vaše kalendáře. Posouvejte přejetím. Zavřít: začít.",
    },
    "sk": {
        "editor.outline": "Nadpisy",
        "editor.no-headings": "V tomto dokumente nie sú nadpisy. Nadpis je riadok, ktorý začína znakom # a medzerou.",
        "wifi.qr-title": "QR kódy",
        "wifi.qr-join": "Pripojiť k {ssid}",
        "wifi.qr-page": "Otvoriť stránku",
        "wifi.qr-off": "Najprv zapnite prístupový bod alebo domácu sieť; kódy potrebujú adresu.",
        "wifi.qr-hint": "Q alebo ťuknutie sem: QR kódy",
        "wifi.is-off": "Wi-Fi je vypnuté. Zapnuté umožní webovú stránku z telefónu alebo počítača: súbory, písanie, knihy, náhľady a nastavenia.",
        "wifi.more": "Ďalšie možnosti: otvorte stránku nižšie v prehliadači.",
        "writer.web-tip": "Viac na webovej stránke: písanie z telefónu alebo počítača, nahrávanie a správa súborov (dlaždica Wi-Fi).",
        "reader.size-hint": "F: veľkosť písma",
        "reader.size-tip": "V knihe mení F veľkosť písma.",
        "hint.swipe": "Posúvajte potiahnutím hore alebo dole",
        "hint.pages": "Listujte potiahnutím alebo ťuknutím na okraj",
        "wifi.no-web-password": "Heslo stránky: zatiaľ žiadne. Vložte kartu FAT32 a reštartujte.",
        "welcome.title": "Vitajte v Inkdecku",
        "welcome.no-card": "Nenašla sa čitateľná karta SD. Vypnite zariadenie, odpojte kábel, vložte kartu microSD a znova zapnite.",
        "welcome.card": "Inkdeck ukladá všetko na kartu microSD naformátovanú na FAT32 (nie exFAT). Kartu vkladajte len do vypnutého zariadenia bez kábla. Nečitateľnú kartu ponúkne dlaždica Písať naformátovať; tým sa vymaže.",
        "welcome.wifi": "Dlaždica Wi-Fi (strana 2 domovskej obrazovky) spustí hotspot inkdeck. Ukazuje heslo hotspotu aj heslo webovej stránky. Otvorte stránku v telefóne alebo počítači a píšte, nahrávajte knihy a súbory, prezerajte PDF a meňte nastavenia.",
        "welcome.tiles": "Písať: vaše dokumenty. Knihy: EPUB a text, F mení veľkosť písma. Diár: vaše kalendáre. Posúvajte potiahnutím. Zavrieť: začať.",
    },
}

WEB = {
    "en": {
        "web.files.confirm-trash": "Move this file to the trash folder? It can be taken back from /trash.",
        "web.files.empty-trash": "Empty trash",
        "web.files.confirm-empty-trash": "Delete every file in the trash for good?",
    },
    "de": {
        "web.files.confirm-trash": "Diese Datei in den Papierkorb verschieben? Sie lässt sich aus /trash zurückholen.",
        "web.files.empty-trash": "Papierkorb leeren",
        "web.files.confirm-empty-trash": "Alle Dateien im Papierkorb endgültig löschen?",
    },
    "fr": {
        "web.files.confirm-trash": "Mettre ce fichier à la corbeille ? Il peut être récupéré dans /trash.",
        "web.files.empty-trash": "Vider la corbeille",
        "web.files.confirm-empty-trash": "Supprimer définitivement tous les fichiers de la corbeille ?",
    },
    "cs": {
        "web.files.confirm-trash": "Přesunout tento soubor do koše? Lze ho vrátit ze složky /trash.",
        "web.files.empty-trash": "Vysypat koš",
        "web.files.confirm-empty-trash": "Natrvalo smazat všechny soubory v koši?",
    },
    "sk": {
        "web.files.confirm-trash": "Presunúť tento súbor do koša? Dá sa vrátiť z priečinka /trash.",
        "web.files.empty-trash": "Vysypať kôš",
        "web.files.confirm-empty-trash": "Natrvalo zmazať všetky súbory v koši?",
    },
}


def main():
    for code, strings in DEVICE.items():
        print(code, "round2 device changed", upsert(os.path.join(ROOT, "lang", code + ".toml"), strings, "key.create"))
    for code, strings in WEB.items():
        print(code, "round2 web changed", upsert(os.path.join(ROOT, "lang", "web", code + ".toml"), strings, "web.files.unused-32"))


if __name__ == "__main__":
    main()
