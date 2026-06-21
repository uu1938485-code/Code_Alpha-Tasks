from scapy.all import sniff, IP

print("Network Sniffer Started... (Press Ctrl+C to stop)")

def packet_callback(packet):
    if packet.haslayer(IP):
        ip = packet[IP]
        print(f"{ip.src} -> {ip.dst}")

sniff(prn=packet_callback, store=False)