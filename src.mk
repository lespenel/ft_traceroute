SRC := main.c \
	   \
	   checksum/checksum_is_valid.c \
	   checksum/checksum_calc.c \
	   \
	   client/client_init.c \
	   client/client_clear.c \
	   client/client_run.c \
	   client/client_send.c \
	   client/client_recv.c \
	   client/handle_packet.c \
	   \
	   icmp/icmp_parse.c \
	   icmp/icmp_print.c \
	   \
	   ip/ip_header_parse.c \
	   ip/ip_header_print.c \
	   ip/iptoa.c \
	   \
	   packet/packet_parse.c \
	   packet/packet_print_dump.c \
	   \
	   options/opt_debug.c \
	   options/opt_handle.c \
	   options/opt_help.c \
	   options/opt_init.c \
	   options/opt_parse.c \
	   options/opt_parse_size_t.c \
	   \
	   utils/print_mem_dump.c \
	   utils/uint16_from_raw.c \
	   utils/uint32_from_raw.c \
	   utils/time.c \
