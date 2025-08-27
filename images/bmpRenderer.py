from PIL import Image, ImageFont, ImageDraw

font = ImageFont.truetype("10x10-monospaced-font.otf", 16)

characters = [
    ("5", "_5"),
    ("4", "_4"),
    ("3", "_3"),
    ("2", "_2"),
    ("1", "_1"),
    ("T", "T"),
    ("R", "R"),
    ("E", "E"),
    ("W", "W"),
    ("Q", "Q"),
    ("G", "G"),
    ("F", "F"),
    ("D", "D"),
    ("S", "S"),
    ("A", "A"),
    ("V", "V"),
    ("C", "C"),
    ("X", "X"),
    ("Z", "Z"),
    ("&", "AMPERSAND"),
    ("}", "RIGHT_CURLY_BRACE"),
    ("{", "LEFT_CURLY_BRACE"),
    ('"', "DOUBLE_QUOTE"),
    ("+", "PLUS_SIGN"),
    ("*", "ASTERISK"),
    (")", "RIGHT_PARENTHESIS"),
    ("(", "LEFT_PARENTHESIS"),
    ("'", "APOSTROPHE"),
    ("-", "MINUS"),
    ("~", "TILDE"),
    ("]", "RIGHTBRACE"),
    ("[", "LEFTBRACE"),
    ("=", "EQUAL"),
    ("6", "_6"),
    ("7", "_7"),
    ("8", "_8"),
    ("9", "_9"),
    ("0", "_0"),
    ("Y", "Y"),
    ("U", "U"),
    ("I", "I"),
    ("O", "O"),
    ("P", "P"),
    ("H", "H"),
    ("J", "J"),
    ("K", "K"),
    ("L", "L"),
    (";", "SEMICOLON"),
    ("B", "B"),
    ("N", "N"),
    ("M", "M"),
    (",", "COMMA"),
    (".", "DOT"),
    ("|", "VERTICAL_BAR"),
    ("?", "QUESTION_MARK"),
    ("/", "SLASH"),
    ("\\", "BACKSLASH"),
    ("_", "UNDERSCORE"),
]


for i in characters:
    string, name = i
    characterImage = Image.new("L", (10, 10), 0)

    draw = ImageDraw.Draw(characterImage)
    # char_bbox = font.getbbox(char)
    if string == ";" or string == "_":
        draw.text((0, -2), string, fill=255, font=font)
    else:
        draw.text((0, 0), string, fill=255, font=font)

    characterImage.save(f"key{name}.bmp")
