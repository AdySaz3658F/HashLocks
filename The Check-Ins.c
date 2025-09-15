typedef struct __attribute__((packed)) {
 	uint8_t comms_ok    : 1;
 	uint8_t power_ok    : 1;
 	uint8_t sensor_ok   : 1;
 	uint8_t location_ok : 1;
 	uint8_t rtc_ok      : 1;
  	uint8_t fw_ok       : 1;
	uint8_t reserved    : 2; 
  	uint32_t timestamp;      
} health_packet_t;


health_packet_t packet = {
  	.comms_ok = 1,
  	.sensor_ok = 1,
  	.timestamp = get_current_timestamp(),
  
};
lora_send(&packet, sizeof(packet));
