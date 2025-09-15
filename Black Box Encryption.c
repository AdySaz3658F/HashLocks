// Function to append a secure log entry
void secure_log_append(log_event_t event, float data) {
	log_entry_t new_entry;
  	new_entry.timestamp = get_secure_timestamp();
  	new_entry.event = event;
  	new_entry.data = data;

 	uint8_t nonce[NONCE_SIZE];
 	uint8_t ciphertext[sizeof(new_entry)];
  	uint8_t auth_tag[AUTH_TAG_SIZE];
  
  	se_generate_nonce(nonce);
  	se_aes_gcm_encrypt(LOG_KEY_HANDLE, nonce,
                    	(uint8_t*)&new_entry, sizeof(new_entry),
                    	NULL, 0, 
                    	ciphertext, auth_tag);

	blackbox_write(next_index, nonce, ciphertext, auth_tag);
  
  	next_index = (next_index + 1) % BLACKBOX_RECORD_COUNT;
}
