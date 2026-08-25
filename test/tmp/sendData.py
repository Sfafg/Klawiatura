import subprocess


def is_game(name):
    return False


def get_current_window():
    result = subprocess.run(
        ["hyprctl", "activewindow", "-j"],
        capture_output=True,
        text=True,
        check=True,
    )

    return subprocess.run(
        ["jq", "-r", ".title"],
        input=result.stdout,
        capture_output=True,
        text=True,
        check=True,
    ).stdout.strip()


def get_mac_by_name(name):
    result = subprocess.run(
        ["bluetoothctl", "devices", "Connected"],
        capture_output=True,
        text=True,
        check=True,
    )

    for line in result.stdout.splitlines():
        parts = line.split(" ", 2)
        if len(parts) == 3 and parts[0] == "Device" and parts[2] == name:
            return parts[1]

    return None


def get_characteristic(mac, uuid):
    commands = "menu gatt\n" f"list-attributes {mac}\n" "quit\n"

    result = subprocess.run(
        ["bluetoothctl"], input=commands, text=True, capture_output=True
    )

    lines = result.stdout.splitlines()
    uuid = uuid.lower()

    for i, line in enumerate(lines):
        if line.strip().lower() == uuid:
            return lines[i - 1].strip()

    return None


def send_data(characteristic, data):
    data = " ".join(str(ord(c)) for c in data)
    commands = (
        "menu gatt\n" f"select-attribute {characteristic}\n" f"write {data}\n" "quit\n"
    )

    result = subprocess.run(
        ["bluetoothctl"], input=commands, text=True, capture_output=True
    )


print(get_current_window())

RX_CHAR = "6e400002-b5a3-f393-e0a9-e50e24dcca9e"

mac = get_mac_by_name("BLE_Keyboard_L")
characteristic = get_characteristic(mac, RX_CHAR)
send_data(characteristic, "g")

mac = get_mac_by_name("BLE_Keyboard_R")
characteristic = get_characteristic(mac, RX_CHAR)
send_data(characteristic, "g")
