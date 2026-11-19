// Saitama — Lang.cpp
// Copyright 2026 Saitama — GPL-3.0-or-later
#include "Lang.h"
#include "Config.h"
#include <string.h>
#include <stdio.h>

namespace ops {
namespace lang {

const char* const kLangNames[LANG_COUNT] = {
    "English", "Italiano", "Francais", "Deutsch", "Espanol"
};

// Translations are ASCII-safe (no accented characters) to guarantee
// rendering with any LVGL font configuration.
static const char* const s_strings[LANG_COUNT][TR_COUNT] = {
    // ── EN ──────────────────────────────────────────────────────────────
    {
        "Device Name",          // TR_DEVICE_NAME
        "Share My Contact",     // TR_SHARE_CONTACT
        "Generate Identity",    // TR_GEN_IDENTITY
        "Channels",             // TR_CHANNELS
        "Radio",                // TR_RADIO
        "Power",                // TR_POWER
        "Radio Mode",           // TR_LORA_DUTY
        "CPU Governor",         // TR_CPU_GOV
        "Brightness",           // TR_BRIGHTNESS
        "Theme",                // TR_THEME
        "Font",                 // TR_FONT
        "Bluetooth",            // TR_BLUETOOTH
        "Speaker",              // TR_SPEAKER
        "GPS",                  // TR_GPS
        "Keyboard Light",       // TR_KB_LIGHT
        "Keyboard Layout",      // TR_KB_LAYOUT
        "Date / Time",          // TR_DATE_TIME
        "Timezone",             // TR_TIMEZONE
        "Firmware Update",      // TR_FW_UPDATE
        "Auto Add Contacts",    // TR_AUTO_ADD
        "Screen Timeout",       // TR_SCR_TIMEOUT
        "Screen Off",           // TR_SCR_OFF
        "Volume",               // TR_VOLUME
        "Notifications",        // TR_NOTIFICATIONS
        "Notification Sound",   // TR_NOTIFY_SOUND
        "Save Messages",        // TR_SAVE_MSGS
        "Show Hops",            // TR_SHOW_HOPS
        "Show RSSI",            // TR_SHOW_RSSI
        "Location Sharing",     // TR_LOCATION
        "Backup & Restore",     // TR_BACKUP
        "Return to Launcher",   // TR_RETURN
        "Language",             // TR_LANGUAGE
        "Storage Password",     // TR_STORAGE_PW
        "DM Retries",           // TR_DM_RETRIES
        "Region Scope",         // TR_SCOPE
        "On",                   // TR_ON
        "Off",                  // TR_OFF
    },
    // ── IT ──────────────────────────────────────────────────────────────
    {
        "Nome Dispositivo",
        "Condividi Contatto",
        "Genera Identita",
        "Canali",
        "Radio",
        "Potenza",
        "Modo Radio",
        "Governatore CPU",
        "Luminosita",
        "Tema",
        "Carattere",
        "Bluetooth",
        "Altoparlante",
        "GPS",
        "Luce Tastiera",
        "Layout Tastiera",
        "Data / Ora",
        "Fuso Orario",
        "Aggiorna Firmware",
        "Aggiungi Contatti Auto",
        "Timeout Schermo",
        "Schermo Off",
        "Volume",
        "Notifiche",
        "Suono Notifica",
        "Salva Messaggi",
        "Mostra Salti",
        "Mostra RSSI",
        "Condividi Posizione",
        "Backup & Ripristino",
        "Torna al Launcher",
        "Lingua",
        "Password Archivio",
        "Tentativi DM",
        "Ambito Regione",
        "Attivo",
        "Inattivo",
    },
    // ── FR ──────────────────────────────────────────────────────────────
    {
        "Nom Appareil",
        "Partager Contact",
        "Generer Identite",
        "Canaux",
        "Radio",
        "Puissance",
        "Mode Radio",
        "Gouverneur CPU",
        "Luminosite",
        "Theme",
        "Police",
        "Bluetooth",
        "Haut-parleur",
        "GPS",
        "Eclairage Clavier",
        "Disposition Clavier",
        "Date / Heure",
        "Fuseau Horaire",
        "Mise a jour FW",
        "Ajout Auto Contacts",
        "Delai Ecran",
        "Extinction Ecran",
        "Volume",
        "Notifications",
        "Son Notification",
        "Sauvegarder Msgs",
        "Afficher Sauts",
        "Afficher RSSI",
        "Partage Localisation",
        "Sauvegarde & Restaur.",
        "Retour Launcher",
        "Langue",
        "Mot de Passe Stockage",
        "Renvois DM",
        "Portee Region",
        "Actif",
        "Inactif",
    },
    // ── DE ──────────────────────────────────────────────────────────────
    {
        "Geraetename",
        "Kontakt teilen",
        "Identitaet erstellen",
        "Kanaele",
        "Radio",
        "Leistung",
        "Funkmodus",
        "CPU-Regler",
        "Helligkeit",
        "Thema",
        "Schriftart",
        "Bluetooth",
        "Lautsprecher",
        "GPS",
        "Tastaturlicht",
        "Tastaturlayout",
        "Datum / Zeit",
        "Zeitzone",
        "Firmware-Update",
        "Kontakte auto add.",
        "Bildschirmtimeout",
        "Bildschirm aus",
        "Lautstaerke",
        "Benachrichtigung",
        "Benachr.-Ton",
        "Nachr. speichern",
        "Hops anzeigen",
        "RSSI anzeigen",
        "Standort teilen",
        "Sicherung & Wiederherst.",
        "Zurueck Launcher",
        "Sprache",
        "Speicher-Passwort",
        "DM-Wiederholungen",
        "Regionsbereich",
        "Ein",
        "Aus",
    },
    // ── ES ──────────────────────────────────────────────────────────────
    {
        "Nombre Dispositivo",
        "Compartir Contacto",
        "Generar Identidad",
        "Canales",
        "Radio",
        "Potencia",
        "Modo Radio",
        "Gobernador CPU",
        "Brillo",
        "Tema",
        "Fuente",
        "Bluetooth",
        "Altavoz",
        "GPS",
        "Luz Teclado",
        "Disposicion Teclado",
        "Fecha / Hora",
        "Zona Horaria",
        "Actualizar Firmware",
        "Agregar Contactos Auto",
        "Tiempo Pantalla",
        "Pantalla Apagada",
        "Volumen",
        "Notificaciones",
        "Sonido Notificacion",
        "Guardar Mensajes",
        "Mostrar Saltos",
        "Mostrar RSSI",
        "Compartir Ubicacion",
        "Copia & Restauracion",
        "Volver Launcher",
        "Idioma",
        "Contrasena Almacen",
        "Reintentos DM",
        "Ambito Region",
        "Activo",
        "Inactivo",
    },
};

const char* tr(TrKey key) {
    uint8_t lang = ops::config::get().uiLanguage;
    if (lang >= LANG_COUNT) lang = LANG_EN;
    return s_strings[lang][key];
}

// ── Phrases (tx) ───────────────────────────────────────────────────────
// English first, then IT, FR, DE, ES. ASCII only, as above. Kept short:
// launcher tiles and two-column popup buttons have little room.
struct Phrase { const char* t[LANG_COUNT]; };
static const Phrase s_phrases[] = {
    { "Chat", "Chat", "Chat", "Chat", "Chat" },
    { "Contacts", "Contatti", "Contacts", "Kontakte", "Contactos" },
    { "Repeaters", "Ripetitori", "Relais", "Repeater", "Repetidores" },
    { "Finder", "Trova", "Chercher", "Suche", "Buscar" },
    { "Heard", "Ascoltati", "Entendus", "Gehoert", "Oidos" },
    { "Map", "Mappa", "Carte", "Karte", "Mapa" },
    { "Advertise", "Annuncia", "Annoncer", "Melden", "Anunciar" },
    { "Advert", "Annuncia", "Annoncer", "Melden", "Anunciar" },
    { "Settings", "Opzioni", "Reglages", "Optionen", "Ajustes" },
    { "Terminal", "Terminale", "Terminal", "Terminal", "Terminal" },
    { "Signal", "Segnale", "Signal", "Signal", "Senal" },
    { "Power", "Energia", "Energie", "Energie", "Energia" },
    { "Regions", "Regioni", "Regions", "Regionen", "Regiones" },
    { "Files", "File", "Fichiers", "Dateien", "Archivos" },
    { "Channels and DMs", "Canali e DM", "Canaux et DM", "Kanaele und DMs", "Canales y DM" },
    { "New messages", "Nuovi messaggi", "Nouveaux messages", "Neue Nachrichten", "Mensajes nuevos" },
    { "saved", "salvati", "enregistres", "gespeichert", "guardados" },
    { "known", "noti", "connus", "bekannt", "conocidos" },
    { "heard this session", "ascoltati ora", "entendus", "gehoert", "oidos" },
    { "Find a node", "Trova un nodo", "Trouver un noeud", "Knoten finden", "Buscar un nodo" },
    { "Announce this node", "Annuncia questo nodo", "Annoncer ce noeud", "Diesen Knoten melden", "Anunciar este nodo" },
    { "Scope", "Ambito", "Portee", "Bereich", "Ambito" },
    { "No scope", "Nessun ambito", "Aucune portee", "Kein Bereich", "Sin ambito" },
    { "Radio stats", "Statistiche radio", "Stats radio", "Funkstatistik", "Estadisticas radio" },
    { "Off", "Spento", "Arret", "Aus", "Apagado" },
    { "Fix", "Fix", "Fix", "Fix", "Fix" },
    { "No fix", "Nessun fix", "Pas de fix", "Kein Fix", "Sin fix" },
    { "Offline map", "Mappa offline", "Carte hors ligne", "Offline-Karte", "Mapa sin conexion" },
    { "Commands and log", "Comandi e log", "Commandes et journal", "Befehle und Log", "Comandos y registro" },
    { "Device setup", "Configurazione", "Configuration", "Einrichtung", "Configuracion" },
    { "Low memory: restart, or turn off Bluetooth", "Memoria bassa: riavvia o spegni il Bluetooth", "Memoire faible : redemarrez ou coupez le Bluetooth", "Wenig Speicher: neu starten oder Bluetooth aus", "Poca memoria: reinicia o apaga el Bluetooth" },
    { "Close", "Chiudi", "Fermer", "Schliessen", "Cerrar" },
    { "Cancel", "Annulla", "Annuler", "Abbrechen", "Cancelar" },
    { "Save", "Salva", "Sauver", "Speichern", "Guardar" },
    { "Exit", "Esci", "Quitter", "Beenden", "Salir" },
    { "Add", "Aggiungi", "Ajouter", "Hinzufuegen", "Anadir" },
    { "On", "Acceso", "Actif", "An", "Activo" },
    { "DM from", "DM da", "DM de", "DM von", "DM de" },
    { "Q.Reply", "Rispondi", "Repondre", "Antworten", "Responder" },
    { "Dismiss", "Chiudi", "Fermer", "Schliessen", "Cerrar" },
    { "Esc: close", "Esc: chiudi", "Esc : fermer", "Esc: schliessen", "Esc: cerrar" },
    { "No messages yet", "Nessun messaggio", "Aucun message", "Keine Nachrichten", "Sin mensajes" },
    { "Channels", "Canali", "Canaux", "Kanaele", "Canales" },
    { "Channel", "Canale", "Canal", "Kanal", "Canal" },
    { "Direct Messages", "Messaggi diretti", "Messages directs", "Direktnachrichten", "Mensajes directos" },
    { "Direct", "Diretto", "Direct", "Direkt", "Directo" },
    { "Type a message...", "Scrivi un messaggio...", "Ecrire un message...", "Nachricht eingeben...", "Escribe un mensaje..." },
    { "Configure Scope", "Imposta ambito", "Choisir la portee", "Bereich festlegen", "Configurar ambito" },
    { "Channel Icon", "Icona canale", "Icone du canal", "Kanalsymbol", "Icono del canal" },
    { "Clear Messages", "Cancella messaggi", "Effacer messages", "Nachrichten loeschen", "Borrar mensajes" },
    { "Notify", "Notifica", "Notifier", "Melden", "Avisar" },
    { "Delete Channel", "Elimina canale", "Supprimer canal", "Kanal loeschen", "Eliminar canal" },
    { "Add Channel", "Aggiungi canale", "Ajouter un canal", "Kanal hinzufuegen", "Anadir canal" },
    { "Name (start with # for standard PSK):", "Nome (# per PSK standard):", "Nom (# pour PSK standard) :", "Name (# fuer Standard-PSK):", "Nombre (# para PSK estandar):" },
    { "Scope:", "Ambito:", "Portee :", "Bereich:", "Ambito:" },
    { "DM recipient", "Destinatario DM", "Destinataire DM", "DM-Empfaenger", "Destinatario DM" },
    { "No contacts or heard peers.\nGo to Heard to discover nodes.", "Nessun contatto o nodo ascoltato.\nApri Ascoltati per trovare nodi.", "Aucun contact ni noeud entendu.\nOuvrez Entendus pour en trouver.", "Keine Kontakte oder Knoten.\nIn Gehoert nach Knoten suchen.", "Sin contactos ni nodos oidos.\nAbre Oidos para buscar nodos." },
    { "Radio not ready - not sent", "Radio non pronta - non inviato", "Radio pas prete - non envoye", "Funk nicht bereit - nicht gesendet", "Radio no lista - no enviado" },
    { "Contact not reachable - not sent", "Contatto non raggiungibile - non inviato", "Contact injoignable - non envoye", "Kontakt nicht erreichbar - nicht gesendet", "Contacto no disponible - no enviado" },
    { "Send failed - not sent", "Invio fallito - non inviato", "Echec de l'envoi - non envoye", "Senden fehlgeschlagen", "Envio fallido - no enviado" },
    { "Default follows Settings > Region Scope 1.", "Predefinito: Opzioni > Ambito Regione 1.", "Par defaut : Reglages > Portee 1.", "Standard: Optionen > Bereich 1.", "Por defecto: Ajustes > Ambito 1." },
    { "Reply", "Rispondi", "Repondre", "Antworten", "Responder" },
    { "Show Path", "Mostra percorso", "Voir le chemin", "Pfad zeigen", "Ver ruta" },
    { "Already in Contacts", "Gia nei contatti", "Deja dans les contacts", "Schon in Kontakten", "Ya en contactos" },
    { "Add Contact", "Aggiungi contatto", "Ajouter contact", "Kontakt hinzufuegen", "Anadir contacto" },
    { "Add Contact (not heard yet)", "Aggiungi contatto (non ascoltato)", "Ajouter (pas encore entendu)", "Hinzufuegen (noch nicht gehoert)", "Anadir (aun no oido)" },
    { "Repeated by", "Ripetuto da", "Repete par", "Wiederholt von", "Repetido por" },
    { "No longer held (last 16 sends)", "Non piu disponibile (ultimi 16 invii)", "Plus conserve (16 derniers envois)", "Nicht mehr gespeichert (letzte 16)", "Ya no guardado (ultimos 16 envios)" },
    { "No repeater heard yet", "Nessun ripetitore ascoltato", "Aucun relais entendu", "Noch kein Repeater gehoert", "Ningun repetidor oido" },
    { "Direct - no repeaters", "Diretto - nessun ripetitore", "Direct - aucun relais", "Direkt - keine Repeater", "Directo - sin repetidores" },
    { "Path not recorded", "Percorso non registrato", "Chemin non enregistre", "Pfad nicht aufgezeichnet", "Ruta no registrada" },
    { "Up to 2 letters, or pick an emoji", "Fino a 2 lettere, o scegli un emoji", "2 lettres max, ou un emoji", "Bis zu 2 Buchstaben oder ein Emoji", "Hasta 2 letras, o un emoji" },
    { "Save Initials", "Salva iniziali", "Sauver initiales", "Initialen speichern", "Guardar iniciales" },
    { "Choose Emoji", "Scegli emoji", "Choisir emoji", "Emoji waehlen", "Elegir emoji" },
    { "Icon", "Icona", "Icone", "Symbol", "Icono" },
    { "No contacts saved.\nGo to Heard to save stations.", "Nessun contatto salvato.\nApri Ascoltati per salvarne.", "Aucun contact.\nOuvrez Entendus pour en ajouter.", "Keine Kontakte gespeichert.\nIn Gehoert Stationen speichern.", "Sin contactos guardados.\nAbre Oidos para guardarlos." },
    { "Direct Message", "Messaggio diretto", "Message direct", "Direktnachricht", "Mensaje directo" },
    { "Share QR", "Condividi QR", "Partager QR", "QR teilen", "Compartir QR" },
    { "Details", "Dettagli", "Details", "Details", "Detalles" },
    { "Favourite", "Preferito", "Favori", "Favorit", "Favorito" },
    { "Remove Favourite", "Togli preferito", "Retirer favori", "Favorit entfernen", "Quitar favorito" },
    { "Set Path", "Imposta percorso", "Definir chemin", "Pfad setzen", "Fijar ruta" },
    { "Reset Path", "Azzera percorso", "Effacer chemin", "Pfad loeschen", "Borrar ruta" },
    { "Delete Contact", "Elimina contatto", "Supprimer contact", "Kontakt loeschen", "Eliminar contacto" },
    { "Block Contact", "Blocca contatto", "Bloquer contact", "Kontakt sperren", "Bloquear contacto" },
    { "Unblock Contact", "Sblocca contatto", "Debloquer contact", "Kontakt entsperren", "Desbloquear contacto" },
    { "Contact", "Contatto", "Contact", "Kontakt", "Contacto" },
    { "Last heard", "Ultimo ascolto", "Dernier contact", "Zuletzt gehoert", "Ultima vez" },
    { "Hops away", "Salti", "Sauts", "Hops", "Saltos" },
    { "Route", "Percorso", "Chemin", "Route", "Ruta" },
    { "Position", "Posizione", "Position", "Position", "Posicion" },
    { "Telemetry", "Telemetria", "Telemetrie", "Telemetrie", "Telemetria" },
    { "none received", "nessuna ricevuta", "rien recu", "nichts empfangen", "nada recibido" },
    { "Public key", "Chiave pubblica", "Cle publique", "Oeffentlicher Schluessel", "Clave publica" },
    { "Hash size:", "Dimensione hash:", "Taille du hash :", "Hash-Groesse:", "Tamano hash:" },
};

uint8_t current() {
    uint8_t lang = ops::config::get().uiLanguage;
    return lang < LANG_COUNT ? lang : (uint8_t)LANG_EN;
}

static const char* _find(const char* en, uint8_t lang) {
    for (const Phrase& p : s_phrases)
        if (strcmp(p.t[0], en) == 0) return p.t[lang];
    return nullptr;
}

const char* tx(const char* en) {
    uint8_t lang = current();
    if (!en || lang == LANG_EN) return en;
    const char* t = _find(en, lang);
    if (t) return t;
    // An LVGL symbol (3-byte UTF-8, U+F000-F8FF) and a space in front, e.g.
    // LV_SYMBOL_OK " Save": translate the words, keep the symbol. Short-lived
    // result (the label copies it); four buffers so a few can be in use.
    if ((uint8_t)en[0] == 0xEF && en[1] && en[2] && en[3] == ' ') {
        t = _find(en + 4, lang);
        if (t) {
            static char buf[4][48];
            static uint8_t next = 0;
            char* b = buf[next];
            next = (uint8_t)((next + 1) & 3);
            snprintf(b, sizeof(buf[0]), "%.4s%s", en, t);
            return b;
        }
    }
    return en;
}

}  // namespace lang
}  // namespace ops
