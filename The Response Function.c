void trigger_tamper_response(tamper_type_t tamper_code) {
	disable_peripherals(); 
  	display_show_error("TAMPERED"); 

  	uint8_t encrypted_log_key[ENC_KEY_SIZE];
  	read_encrypted_log_key(encrypted_log_key);

	send_tamper_alert(tamper_code, encrypted_log_key);

 
 	secure_element_erase_volatile_keys();
  	while(1)
}
