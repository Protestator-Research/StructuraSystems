# Abgleich: grafische Notation der SysML-v2-Spezifikation ↔ Diagrammeditor

Grundlage: *OMG Systems Modeling Language v2.1, Beta 2, Part 1*. Geprüft wurden alle Zeilen der Tabellen
„Representative Notation“ (Tabellen 1–26, Kap. 7) und die grafische BNF (Kap. 8.2.3) einschließlich der Standard-Views
(Tabelle 34, Kap. 9.2.20). Die KerML-Spezifikation, die API-Spezifikation und die v1→v2-Transformation definieren
keine grafische Notation; aus ihnen ergibt sich nichts für die Diagramme.

Prüfmethode: Für jede Tabelle wurde ein Beispiel in SysML v2 geschrieben, das der strenge Parser der App annimmt
(zwölf Testdateien, nicht im Repository). Jedes Beispiel wurde in alle Views des Editors geladen. Die Knoten, Compartments
und Kanten wurden als Liste ausgegeben (`qmlt dump`) und die Views als Bild gerendert (`qmlt shot`). Zusätzlich wurde
der Round trip geprüft (`rt`): Alle Beispiele sind verlustfrei und stabil, auch dort, wo der Editor sie nur als Text
führt.

Stand: nach der Umsetzung der Pakete P1–P7 (Oktober 2026): 89 ja / 23 teilweise / 6 nein (vorher 36 / 42 / 39).

Status:

- **ja**: wie in der Spezifikation gezeichnet.
- **teilweise**: dargestellt, aber in einer anderen Form (Schlüsselwort, Linienart, Compartment statt Kante, …).
- **nein**: nicht grafisch. Die Anweisung bleibt als Text erhalten (Eintrag „other“ oder Textknoten) oder wird gar nicht angezeigt.

## 1 Abhängigkeiten (Tab. 1, 8.2.3.3)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| Dependency | gestrichelte Linie, offene Spitze | so gezeichnet | ja |
| n-äre Dependency | Linien laufen in einem Punkt zusammen | Punkt mit Segmenten (Clients gestrichelt ohne Spitze, Supplier mit offener Spitze); Enden im Kantendialog | ja |

## 2 Annotationen (Tab. 2, 8.2.3.4)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| Kommentar (ohne/mit Namen) | Notizsymbol mit Eselsohr, ggf. «comment» Name | Notiz mit Eselsohr; «comment» wenn das Schlüsselwort geschrieben ist | ja |
| Documentation `doc` | Notiz «doc», Compartment *doc* | Notiz «doc»; bei Requirements/Cases Compartment *doc* | ja |
| doc mit `locale` | «doc» locale "…" | so gezeichnet | ja |
| Textual Representation `rep` | Notiz «rep» language "…" body | so gezeichnet, auch die Kurzform `language "…" /* … */` | ja |
| Annotation (gestrichelte Linie zum Element bzw. zu einem Compartment-Eintrag) | gestrichelte Linie ohne Spitze | so gezeichnet; Label nennt den Compartment-Eintrag; Linie ziehen/löschen schreibt `about` | ja |

## 3 Pakete und Namensräume (Tab. 3, 8.2.3.5)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| Paket, Name im Tab / im Rumpf | Ordnersymbol | Rahmen mit Tab, im Tab nur der Name | ja |
| Paket mit geschachtelten Elementen | Elemente im Paketrahmen | so gezeichnet | ja |
| Paket mit textuellem Compartment *members* / *packages* / *relationships* | Liste | Pakete sind Rahmen; *relationships* nur für Elemente („Alle Compartments“) | teilweise |
| «alias» X for Y | Rechteck «alias» | so gezeichnet | ja |
| importiertes Paket (gestrichelt), «private» | gestrichelter Paketrahmen | Bibliotheken (ISQ, ScalarValues) gestrichelt; Pakete des Modells über die «import»-Kante | teilweise |
| Owned Membership ⊕ / Unowned Membership ○ mit Aliasname | Linie mit Kreis-Plus bzw. Kreis | Besitz durch Schachtelung (gleichwertige Notation); Aliasnamen im Namensfeld des Ziels | teilweise |
| Import-Kante «import», «import»*, «import»** | gestrichelt, offene Spitze, Label mit Sichtbarkeit | so gezeichnet („«private import» *“) | ja |

## 4 Definition und Usage (Tab. 4, 8.2.3.6)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| Definition eckig, Usage abgerundet | – | so gezeichnet, auch für Action-, State-, View- und Metadata-Usages | ja |
| Kurzname `<PD2>`, `<'p#2'>` | im Namensfeld | so gezeichnet | ja |
| qualifizierter Name, «alias»-Liste im Namensfeld | im Namensfeld | «alias»-Liste unter dem Namen; qualifizierte Namen nur in Grid/Browser View (im Diagramm zeigt die Schachtelung den Besitzer) | teilweise |
| abstract | «abstract part def», Name kursiv | so gezeichnet | ja |
| variation / variant | «variation part def», «variant part» | so gezeichnet | ja |
| geerbte Features `^` | `^name` | so gezeichnet | ja |
| subsets / redefines … = … im Namensfeld | im Namensfeld | so gezeichnet (`:>> part2`, `redefines part1 = part4`) | ja |
| Subclassification, Subsetting | hohles Dreieck | so gezeichnet | ja |
| Defined by | hohles Dreieck mit `:` | so gezeichnet (auch attribute- und port-Usages auf Paketebene) | ja |
| Redefinition | hohles Dreieck mit Querstrich | so gezeichnet (nur wenn das redefinierte Feature geerbt ist; `part8 redefines part1` zu einem Geschwister ohne Kante) | teilweise |
| Reference Subsetting (`references`, `::>`) | hohles Dreieck mit vier Punkten | so gezeichnet zwischen Usages; `perform action a1 references a3` steht als Eintrag in *perform actions* | teilweise |
| Feature Membership composite / ref | gefüllte / hohle Raute | so gezeichnet, `ref` zusätzlich gestrichelt | ja |
| Variant Membership | Kreis-Plus am variation-Element | so gezeichnet | ja |
| Compartments *variants*, *variant parts*, *features*, *relationships* | Listen | *variants*, *relationships* mit „Alle Compartments“; *features* nein | teilweise |

## 5–8 Attribute, Enumerationen, Occurrences, Items (Tab. 5–8, 8.2.3.7–8.2.3.10)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| attribute def / enum def / occurrence def / item def (+ Compartments) | eckig | so gezeichnet | ja |
| attribute-Usage auf Paketebene | abgerundeter Knoten | «attribute» mass : Mass = … | ja |
| Compartment *attributes* | `[1..*] ordered nonunique`, `redefines`, `:>>`, `subsets`, `=`, `:=`, `/derived`, `readonly`, `abstract` | so gezeichnet; `derived`/`readonly` nimmt der Parser der App nicht an | ja |
| Compartment *enums* (Name / `= wert [einheit]`) | Liste | so gezeichnet | ja |
| occurrence usage, individual def/usage | «individual occurrence def» | so gezeichnet | ja |
| Timeslice / Snapshot mit Portion Membership | Halbscheibe am Besitzer | so gezeichnet | ja |
| Compartments *occurrences*, *individuals*, *timeslices*, *snapshots* | Listen | mit „Alle Compartments“ (sonst als Knoten) | ja |
| Event Occurrence, Kante «event» | Knoten «event occurrence» + Kante | Compartment *events* bzw. Punkt auf der Lebenslinie | teilweise |
| item usage, Compartment *items* | – | so gezeichnet | ja |
| `*-ref` gestrichelt | gestrichelter Rahmen | bei `ref part` / `ref item` (und `ref port` auf Paketebene) | ja |

## 9–10 Parts und Ports (Tab. 9–10, 8.2.3.11–8.2.3.12)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| part def / part (+ Compartments *parts*) | – | so gezeichnet | ja |
| Ports auf dem Rand | an allen vier Seiten; Richtungssymbol im Port, Port mit Unterports als Leiste | an allen Seiten verschiebbar, Richtungssymbol in/out/inout; Unterports als eigene Ports, nicht als Leiste | teilweise |
| port def, port usage auf Paketebene | – | port def eckig, port-Usage auf Paketebene abgerundet «port» | ja |
| Compartments *ports*, *directed features* | Listen | so gezeichnet | ja |
| konjugierter Port `~P` | `: ~P` | so gezeichnet, Richtung gespiegelt | ja |
| Part mit Interconnection-Compartment | Teile, Ports, Verbindungen im Part | View „Interconnection“ | ja |
| geerbte Ports (über die Definition, `part1 : Part1`) im Interconnection View | auf dem Rand der Usage | auf dem Rand der Usage; Connections, Interfaces und Flows enden dort (`connect tank.fuelOut to engine.fuelIn`); neue Verbindungen zwischen geerbten Ports ziehbar | ja |
| perform: «perform action» mit hohler Raute, Kante «perform» | – | Compartment *perform actions* + Kante «perform» mit offener Spitze | teilweise |
| perform-action-Usage mit Rumpf als Ablauf | Action-Flow-Compartment | `perform action x { … }` mit Rumpf ist ein Kontext des Behavior View | ja |
| Swimlanes («performer») | gestrichelte Bahnen | eine Bahn je Part, der Aktionen des Kontexts ausführt («performer» part0.part1 / perform actions) | ja |

## 11–14 Connections, Interfaces, Allocations, Flows (Tab. 11–14, 8.2.3.13–8.2.3.16)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| connection def mit Compartment *ends* | – | so gezeichnet | ja |
| connection def als Linie zwischen Definitionen (Rollenname, Multiplizität) | Assoziationslinie | Linie zwischen den Definitionen der Enden mit Rollen und Multiplizitäten, Punkt bei mehr als zwei Enden; zusätzlich der Knoten der Definition | ja |
| Connection-Usage als Linie mit Label `name : Def` | – | so gezeichnet | ja |
| Connection mit Richtungspfeil | offene Spitze am Ziel | fehlt | nein |
| n-äre Connection `connect (a, b, c)` | Punkt mit Segmenten | so gezeichnet | ja |
| Enden mit Multiplizität `connect [0..1] a to [1] b` | an den Linienenden | so gezeichnet, im Kantendialog editierbar | ja |
| Connection-/Interface-/Allocation-Usage als Knoten | abgerundet, *ends* | fehlt (nur als Linie) | nein |
| Nested Connection (über Teilegrenzen), Proxy-Verbindung | Linie bzw. Punkt auf dem Rand | gezeichnet; Routing überlagert teils Labels | ja |
| Binding `=` | Linie mit `=` | so gezeichnet (auch zwischen Pins) | ja |
| interface def (*ends*) | Compartment *ends* | so gezeichnet | ja |
| Interface zwischen Ports | Linie mit Label | so gezeichnet, auch zu geerbten Ports | ja |
| Interface als Knoten mit inneren Verbindungen | gestrichelt angehängter Knoten | fehlt | nein |
| allocation def (*ends*), Kante «allocate» | durchgezogen, offene Spitze | so gezeichnet | ja |
| Unterallokation | Raute auf der Allokationskante, Unterkante zwischen den Aktionen | zweite Kante zwischen den Parts mit Label „pa1 → pa2“ | teilweise |
| Compartments *connections*, *interfaces*, *allocations*, *flows* | Listen | mit „Alle Compartments“ | ja |
| Flow zwischen Ports/Parts | Linie mit gefüllter Spitze bzw. Dreieck auf der Linie | gefülltes Dreieck auf der Linie, Label „of Item1“ | ja |
| Flow zwischen Aktionsparametern (Pins) | Pins am Aktionsrand, Pfeil | Pin zu Pin mit gefüllter Spitze; neue Flows von Pin zu Pin ziehbar | ja |
| succession flow | gestrichelt, gefüllte Spitze | so gezeichnet | ja |
| flow def, Flow als Knoten | Knoten | flow def ja (*ends*); Flow als Knoten nein | teilweise |
| Message im Sequenzdiagramm | Lebenslinien, offene Spitze, «message» of T | so gezeichnet, Label „msg1 of Item1“ | ja |
| Message im Interconnection View | `.ev1` → `.ev2` | Linie mit offener Spitze zwischen den Parts; ohne Event-Punkte | teilweise |

## 15 Aktionen (Tab. 15–16, 8.2.3.17)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| action def / action (+ Compartments *actions*, *perform actions*, *parameters*) | – | so gezeichnet, Usage abgerundet | ja |
| Parameter als Pins am Rand (in/out/inout) | Pins mit Richtungssymbol | in oben, out unten, inout rechts, mit Richtungssymbol; die Parameter des Kontexts am Rahmen (in links, out rechts) | ja |
| Action-Flow View im Rahmen | Rahmen mit Tab | so gezeichnet | ja |
| Succession, Guard `[g]`, `else` | gestrichelt, offene Spitze | so gezeichnet | ja |
| start / done | Punkt / Punkt im Ring | so gezeichnet | ja |
| fork / join, decide / merge (mit Namen) | Balken / Raute | so gezeichnet | ja |
| terminate | ⊗ | so gezeichnet | ja |
| «assign» x := 1 | – | so gezeichnet | ja |
| «send action» / «accept action» mit Fahnensymbol | Fahne im Knoten | so gezeichnet | ja |
| «if» mit *if condition* / *then body* / *else body* | Compartments | so gezeichnet | ja |
| «loop» (while, until, for) mit *while condition*, *loop body*, *until condition*, *for iterator* | Schlüsselwort «loop» für alle Schleifen | so gezeichnet | ja |
| Compartment *performed by* | Liste | als „performed by …“ im Compartment *relationships* („Alle Compartments“) | teilweise |

## 17 Zustände (Tab. 17, 8.2.3.18)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| state def / state, Compartment *state actions* (entry/do/exit) | – | so gezeichnet, Usage abgerundet | ja |
| State-Transition View mit Start → Zustand | durchgezogener Pfeil ohne Guard | so gezeichnet | ja |
| Transition `trigger[guard] / effect` | durchgezogen, offene Spitze | so gezeichnet | ja |
| Transition zu `done` | Pfeil zum Endpunkt | so gezeichnet, auch ziehbar | ja |
| parallele Zustände «parallel» | Regionen im Zustand | so gezeichnet | ja |
| exhibit state (eigene Usage) | «exhibit state» mit Raute | Compartment *exhibit states* | teilweise |
| exhibit-Kante «exhibit» (Referenz `exhibit s;`) | Kante | so gezeichnet, ziehbar | ja |
| entry/do/exit als eigene Knoten im View, state-ref gestrichelt | – | fehlt | nein |
| Compartments *states*, *exhibit states*, *exhibited by*, *successions* | Listen | *states*, *exhibit states* ja; *exhibited by* in *relationships*; *successions* nein | teilweise |

## 18–20 Berechnungen, Constraints, Anforderungen (Tab. 18–20, 8.2.3.19–8.2.3.21)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| calc def / calc mit Compartment *result* | Ausdruck im *result* | so gezeichnet (auch unbenanntes `return : T;`) | ja |
| constraint def / constraint (+ *constraints*, *assert constraints*) | – | *parameters*, *expression* | ja |
| assert per Referenz `assert c;` bzw. Kante «assert» | Kante | so gezeichnet, ziehbar | ja |
| requirement def / requirement mit `<R1>`, *doc*, *subject*, *require constraints*, *assume constraints* | getrennte Compartments | so gezeichnet | ja |
| Kanten «assume» / «require» zu Constraints | durchgezogen | so gezeichnet, ziehbar | ja |
| «frame» zu concern | durchgezogen, offene Spitze | so gezeichnet | ja |
| «satisfy» (Kurzform) | durchgezogen, offene Spitze | so gezeichnet | ja |
| «satisfy requirement» Langform (references) | Raute + Reference-Subsetting | so gezeichnet | ja |
| concern, viewpoint | Knoten | so gezeichnet | ja |
| subject / actor / stakeholder als eigene Knoten mit Linie zum Requirement | «subject», Strichmännchen, «stakeholder» | Compartments im Structure View; im Use Case View «subject»-Knoten und Strichmännchen mit Linien | teilweise |
| Compartments *requirements*, *satisfies*, *satisfy requirements*, *frames*, *concerns*, *stakeholders* | Listen | *stakeholders* ja; *satisfies* in *relationships*; Rest nein | teilweise |

## 21–23 Analyse, Verifikation, Use Cases (Tab. 21–23, 8.2.3.22–8.2.3.25)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| analysis/verification/use case def + usage mit *subject*, *objective* | – | so gezeichnet; *objective* zeigt bei Verifikationen nur „objective“ statt `verify requirement1` | teilweise |
| «verify» | durchgezogen, offene Spitze | so gezeichnet | ja |
| Compartments *analyses*, *verifications*, *verifies*, *verified requirements*, *verification methods*, *include use cases* | Listen | *include use cases* ja; *verifies* in *relationships*; Rest nein | teilweise |
| Use Case mit Actors, «include» | abgerundetes Rechteck «use case», Strichmännchen, «subject»-Knoten, «include» durchgezogen | so gezeichnet | ja |
| «include use case»-Usage als Knoten | Knoten | so gezeichnet | ja |

## 24–26 Views und Metadaten (Tab. 24–26, 8.2.3.26–8.2.3.27, 9.2.20)

| Notation | Spezifikation | Editor | Status |
| --- | --- | --- | --- |
| view def / view mit *viewpoints*, *exposes*, *filters*, *rendering* | Compartments | *exposes*, *filters*, *rendering*; *viewpoints* nein; Usage abgerundet | teilweise |
| viewpoint def / viewpoint, frame, frames compartment | – | viewpoint und «frame» ja, Compartment nein | teilweise |
| «expose»-Kante (`*`, `**`) | gestrichelt | so gezeichnet, ziehbar | ja |
| Diagrammrahmen (framed view) «view» Name : Def mit Info-Compartments | Rahmen mit Tab, Info-Felder | Structure View „durch eine View“: nur das Exponierte (mit `filter @Metadaten`), Rahmen «view» Name : Def, Info-Feld mit expose/filter/render | ja |
| Standard-Views: General, Interconnection, Action Flow, State Transition, Sequence | Tab. 34 | alle fünf vorhanden (Structure, Interconnection, Behavior, Behavior, Sequence) | ja |
| Standard-Views: Grid (Tabelle/Matrix), Browser | Tab. 34 | Grid View (Beziehungsmatrix satisfy/verify/allocate/connect/dependency, Klick fügt hinzu bzw. entfernt), Browser View (Besitzbaum) | ja |
| Standard-View: Geometry | Tab. 34 | fehlt | nein |
| Tree View (Kompositionsbaum) | – | im Structure View enthalten | ja |
| Metadaten-Usage | Notiz «metadata» Def + Werte, gestrichelte Linie zum Element | so gezeichnet | ja |
| `@Def { … }` im Element | Compartment *metadata* | so gezeichnet | ja |
| metadata def (*attributes*), SemanticMetadata (*features*) | – | metadata def ja; *features* nein | teilweise |
| benutzerdefinierte Schlüsselwörter «#keyword def» | eigener Name im Schlüsselwortfeld | Text | nein |

## Zusätzlich im Editor (nicht in SysML v2 definiert)

Der Parametric View ist eine SysML-v1-Diagrammart. SysML v2 erlaubt sie als benutzerdefinierte View, normiert sie aber
nicht. Das ist zulässig und kein Abweichungspunkt.

Der Schalter „Alle Compartments“ im Structure View blendet die Compartments *relationships*, *connections*,
*interfaces*, *flows*, *allocations*, *variants*, *occurrences*, *individuals*, *timeslices* und *snapshots* ein. Ohne ihn
zeigt der Editor dieselben Inhalte als Knoten und Kanten.

## Zusammenfassung: was noch fehlt oder abweicht

1. **Knoten für Verbindungen**: Connection-, Interface-, Allocation- und Flow-Usages als eigener Knoten
   (Elaboration, B.17/B.19) und Interfaces mit inneren Verbindungen.
2. **Connection mit Richtungspfeil**.
3. **Geometry View** (Tab. 34).
4. **Eigene Knoten** für entry/do/exit-Aktionen im State-Transition View, «perform action»-Usage mit Raute und
   Reference-Subsetting-Kante, Event-Punkte (`.ev1`) der Messages im Interconnection View, subject/actor/stakeholder als
   Knoten im Structure View.
5. **Compartments**: *members*/*packages* von Paketen, *features*, *successions*, *requirements*, *frames*, *concerns*,
   *analyses*, *verifications*, *verification methods*, *viewpoints*.
6. **Benutzerdefinierte Schlüsselwörter** «#keyword def» und *features* von SemanticMetadata.
7. Details: Unterports als Leiste, Unterallokation als Raute auf der Kante, gestrichelte Rahmen importierter Pakete
   des Modells, ⊕/○-Membership-Linien (die Schachtelung ist die gleichwertige Notation), Redefinition zu einem
   Geschwister, *objective* einer Verifikation.

Grenzen des Parsers der App (kein Mangel des Editors): unbenanntes `rep`, `comment about …` ohne Namen,
`entry; then s;`, benannte send-Aktionen, `derived`/`readonly` werden vom strengen Parser abgelehnt. Der Editor liest
und zeichnet sie trotzdem; die Werkzeuge des Editors schreiben die angenommenen Formen (`comment comment1 about …`,
`rep rep1 language …`, `entry; if true then s;`).
