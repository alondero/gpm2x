/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Names the program prints.
 *
 * Starting values of the original program; see README.md in this folder for what the licence covers.
 */

/* The menu bar. & stands before the underlined letter and ~ is a line. */
unsigned char *file_menu_lines[7] = {
    "&Open...",
    "&Save",
    "Save &As...",
    "~",
    "&Restart",
    "E&xit",
    "@"
};

unsigned char *options_menu_lines[8] = {
    "&Sound",
    "~",
    "&Customise",
    "~",
    "&Hot Icons Toolbar",
    "&Main Screen",
    "&News After Race",
    "@"
};

unsigned char *help_menu_lines[4] = {
    "&Help",
    "&Credits",
    "&About",
    "@"
};

unsigned char *ability_names[10] = {
    "Fair ",
    "Average",
    "Reasonable",
    "Good ",
    "Very Good",
    "Excellent",
    "Great",
    "Superb",
    "Outstanding",
    "Ace  "
};

unsigned char *morale_names[5] = {
    "Very Low",
    "Low",
    "Average",
    "High",
    "Very High"
};

/* prepare_game_data writes rating_bars over these texts, so they must be writable. */
unsigned char *supplier_bars[10] = {
    "Fair",
    "Average",
    "Reasonable",
    "High",
    "Very High",
    "Excellent",
    "Great",
    "Superb",
    "Outstanding",
    "Brilliant"
};

/* No code uses these grades and engine names. */
char unused_driver_grades[5][25] = {"Rookie", "Test Driver", "Winner", "Ace", "Veteran"};

unsigned char *unused_engine_names[16] = {
    "V10              ",
    "V10              ",
    "Zetec-R V8       ",
    "Mugen-Honda V10  ",
    "Hart V10         ",
    "Lamborghini      ",
    "V12              ",
    "V10              ",
    "V10              ",
    "V10              ",
    "V10              ",
    "V10              ",
    "HB V8            ",
    "V10x             ",
    "V10              ",
    "V10              "
};

/* By team. */
unsigned char *manager_names[16] = {
    "Flavio Briatore    ",
    "Frank Williams     ",
    "Jean Todt          ",
    "Ron Dennis         ",
    "Bruno Michel       ",
    "Eddie Jordan       ",
    "Peter Sauber       ",
    "Ken Tyrrell        ",
    "Jackie Oliver      ",
    "Gian Carlo Minardi ",
    "Guido Forti        ",
    "Simon Hall         ",
    "Tyrone Falconer    ",
    "Robert Brent       ",
    "Keith Wiggins      ",
    "Charlie Moody      "
};

/* The 19 components, then the nine lines of research. */
unsigned char *component_names[28] = {
    "Electrical System",
    "Cooling System",
    "Gear Box",
    "Suspension",
    "Brake System",
    "Transmission",
    "E.M.S.",
    "Steering System",
    "Fuel Injection",
    "Radiator",
    "Fuel Tank",
    "Side Pods",
    "Air Box",
    "Front Wing",
    "Rear Wing",
    "Stepped Bottom",
    "Skirt",
    "Vanes",
    "Nose Cone",
    "Active Suspension",
    "Traction Control",
    "Turbo",
    "Advanced Steering",
    "Skirt",
    "Semi Automatic Gears",
    "Fully Automatic Gears",
    "Advanced Suspension",
    "ABS"
};

/* The parts of each component. - is a part that does not exist. */
unsigned char *brake_names[16] = {
    "Dynamax",
    "Vent 1000",
    "Sturgeon",
    "XK 413",
    "XK 415",
    "Solid 2",
    "Dyna-200",
    "Vent 2000",
    "Mauser XX",
    "XK 417",
    "XK 511",
    "Solid 3",
    "Solid 4",
    "XK 516",
    "Caterham",
    "In-House"
};

unsigned char *engine_management_names[16] = {
    "Schek 100",
    "SSEEP-FR",
    "SSEEP-Com",
    "IEFP No.2",
    "Schek 900",
    "IEFP Red",
    "HPEP 12v",
    "HNEP 6v",
    "HNEP 12v",
    "TTRP 12v",
    "RVF-Turbo",
    "IEFP I",
    "FPA 12v",
    "IEFP II",
    "RVF - II",
    "In-House"
};

unsigned char *cooling_system_names[16] = {
    "238mm",
    "276mm",
    "300mm",
    "320mm",
    "335mm",
    "372mm",
    "418mm",
    "266mm",
    "319mm",
    "276mm LP",
    "300mm LP",
    "320mm LP",
    "335mm LP",
    "372mm LP",
    "418mm LP",
    "In-House"
};

unsigned char *gear_box_names[16] = {
    "Lita",
    "Vista",
    "Horizon",
    "Carter",
    "Kodas",
    "STK",
    "Brock",
    "VWK",
    "Eagle",
    "FTech",
    "FTech 2",
    "Cologne",
    "Kyoto",
    "FTech 3",
    "Essex",
    "In-House"
};

unsigned char *suspension_names[16] = {
    "Eibach",
    "S-Pax",
    "Morgan",
    "Trakspar",
    "Mod. Coil",
    "Eibech Pro",
    "Bilstein",
    "Koni",
    "G P Struts",
    "Iamex",
    "Bilstein Pro",
    "G P Coil Over",
    "Iamex Race",
    "Koni Sport",
    "Suplex",
    "In-House"
};

unsigned char *steering_names[16] = {
    "Revol",
    "Moto",
    "Tournier",
    "Revol II",
    "Moto II",
    "Tournier II",
    "Revol III",
    "Moto III",
    "Moto IV",
    "Tournier III",
    "Revol IV",
    "Revol V",
    "Tournier IV",
    "Moto V",
    "Revol V",
    "In-House"
};

unsigned char *side_pod_names[16] = {
    "SP I",
    "SP II",
    "SP III",
    "SP IV",
    "SP V",
    "SP VI",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-"
};

unsigned char *tyre_names[16] = {
    "Wet -used",
    "E compound -used",
    "D compound -used",
    "C compound -used",
    "B compound -used",
    "A compound -used",
    "Wet",
    "Dry",
    "Dry",
    "Dry",
    "Dry",
    "Dry",
    "-",
    "-",
    "-",
    "-"
};

/* No code uses these. */
unsigned char *unused_tyre_letters[16] = {
    "W",
    "E",
    "D",
    "C",
    "B",
    "A",
    "W",
    "E",
    "D",
    "C",
    "B",
    "A",
    "-",
    "-",
    "-",
    "-"
};

unsigned char *transmission_names[16] = {
    "Fourtrax 100",
    "Trans 1000",
    "Univers A",
    "Model 4",
    "Linkman X",
    "Fourtrax 500",
    "Chase TXB",
    "Univers B",
    "Transmission 9",
    "Trans 2000",
    "Linkman XX",
    "Model 7",
    "Fourtrax 1000",
    "Univers C",
    "Trans 3000",
    "In-House"
};

unsigned char *electrical_system_names[16] = {
    "DVS Blue",
    "Auto 12",
    "Spark A",
    "Elect I",
    "Aegis",
    "DVS Red",
    "Elect II",
    "Meteor",
    "Spark B",
    "Marquis",
    "DVS Gold",
    "Tempest I",
    "Elect IV",
    "Spark C",
    "Tempest II",
    "In-House"
};

unsigned char *air_box_names[16] = {
    "Standard",
    "Lateral",
    "Single",
    "Closed",
    "Horiz.",
    "Trad.",
    "Double",
    "Open",
    "Wing",
    "Vertical",
    "Sail",
    "Treble",
    "Large",
    "Quad.",
    "Variable",
    "In-House"
};

unsigned char *front_wing_names[16] = {
    "Single",
    "Vented",
    "D-Vented",
    "Double",
    "DD-Vented",
    "Treble",
    "In-House",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-"
};

unsigned char *rear_wing_names[16] = {
    "Single",
    "Vented",
    "D-Vented",
    "Double",
    "DD-Vented",
    "Treble",
    "In-House",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-"
};

unsigned char *stepped_bottom_names[16] = {
    "Very High",
    "High",
    "Standard",
    "Low",
    "Very Low",
    "Absent",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-"
};

unsigned char *skirt_names[16] = {
    "Off",
    "On",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-"
};

unsigned char *vane_names[16] = {
    "None",
    "Simple",
    "Vented",
    "Double",
    "Two",
    "In-House",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-"
};

unsigned char *fuel_tank_names[16] = {
    "Tank 100%",
    "Tank 90%",
    "Tank 80%",
    "Tank 70%",
    "Tank 60%",
    "Tank 50%",
    "Tank 40%",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-"
};

unsigned char *nose_cone_names[16] = {
    "Conventional",
    "Raised",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-",
    "-"
};

/* By sponsors[].id. */
unsigned char *sponsor_names[26] = {
    "Alonso Oil    ",
    "Blaze         ",
    "Cola Cola     ",
    "Dion          ",
    "Ecco          ",
    "Finetech      ",
    "Gianti        ",
    "Horst Werks   ",
    "Indigo Cable  ",
    "Jensen CAD    ",
    "KTV           ",
    "Lanzo Ltd.    ",
    "Metals Inc.   ",
    "Neal Foods    ",
    "Ost West      ",
    "Peter Group   ",
    "Quick Express ",
    "Rik's Tools   ",
    "Speer Gmbh    ",
    "Torrey Ships  ",
    "Uncle Inc.    ",
    "Venom Inc.    ",
    "Wood Supplies ",
    "Xavia Oil Co. ",
    "Yakimato      ",
    "ZVM Inc.      "
};

unsigned char *sponsor_contact_names[26] = {
    "Roger Entwhistle",
    "Matthew Sommersbird",
    "Nigel Eames",
    "Art Robinson",
    "Jonathan Wileman",
    "Margaret Clarke",
    "Mael Sparks",
    "Thomas Townsend",
    "Ernie Cass",
    "Arthur Quarrie",
    "Julian Blackhall",
    "Griffin Young",
    "Franklin Thaxter",
    "Evan Snaith",
    "Angus Gregory",
    "Frederick McGee",
    "Brian Beeston",
    "Roger Collins",
    "John Beckett",
    "George C. Essay",
    "Jeremy Jones",
    "Klaus Schmitt",
    "Ian Bradley",
    "Thomas Taylor",
    "Simon Brown",
    "Giles Hunter"
};

unsigned char *security_adviser_names[5] = {
    "Bertram Jarvis",
    "Charles Partovi",
    "Justine Hughes",
    "Helena Watkins",
    "Louise Frischman"
};

unsigned char *research_line_names[9] = {
    "Active Suspension",
    "Traction Control",
    "Turbo",
    "Advanced Steering",
    "Skirt",
    "Semi Automatic Gears",
    "Fully Automatic Gears",
    "Advanced Suspension",
    "ABS"
};

unsigned char *country_names[24] = {
    "Brazil",
    "Spain",
    "Germany",
    "Belgium",
    "Japan",
    "Canada",
    "Italy",
    "Argentina",
    "San Marino",
    "France",
    "Australia",
    "Portugal",
    "Monaco",
    "Great Britain",
    "Hungary",
    "America",
    "Eire",
    "Austria",
    "Netherlands",
    "Finland",
    "South Africa",
    "Poland",
    "Denmark",
    "Iceland"
};

unsigned char *nationality_names[24] = {
    "Brazilian",
    "Spanish",
    "German",
    "Belgium",
    "Japanese",
    "Canadian",
    "Italian",
    "Argentinean",
    "San Marino",
    "French",
    "Australian",
    "Portugese",
    "Monaca",
    "British",
    "Hungarian",
    "American",
    "Irish",
    "Austrian",
    "Dutch",
    "Finnish",
    "South African",
    "Polish",
    "Danish",
    "Icelander"
};
