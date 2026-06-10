#include <pebble.h>

static Window *s_window;
static TextLayer *s_text_layer;
static TextLayer *s_title_layer;

void send_message() {
  DictionaryIterator *dict = NULL;
  app_message_outbox_begin(&dict);
  if(dict == NULL){
    APP_LOG(APP_LOG_LEVEL_DEBUG, "Failed to oppen outbox");
  }
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Trying to send message");
  dict_write_cstring(dict, MESSAGE_KEY_dummy, "HELLO");
  app_message_outbox_send();
}

static void prv_select_click_handler(ClickRecognizerRef recognizer, void *context) {
  text_layer_set_text(s_text_layer, "Select");
}

static void prv_up_click_handler(ClickRecognizerRef recognizer, void *context) {
  text_layer_set_text(s_text_layer, "Up");
}

static void prv_down_click_handler(ClickRecognizerRef recognizer, void *context) {
  send_message();
}

static void prv_click_config_provider(void *context) {
  window_single_click_subscribe(BUTTON_ID_SELECT, prv_select_click_handler);
  window_single_click_subscribe(BUTTON_ID_UP, prv_up_click_handler);
  window_single_click_subscribe(BUTTON_ID_DOWN, prv_down_click_handler);
}

static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_text_layer = text_layer_create(GRect(0, 72, bounds.size.w, 20));
  text_layer_set_text(s_text_layer, "Press a button");
  text_layer_set_text_alignment(s_text_layer, GTextAlignmentCenter);
  layer_add_child(window_layer, text_layer_get_layer(s_text_layer));

  s_title_layer = text_layer_create(GRect(0,0, bounds.size.w, 20));
  text_layer_set_text(s_title_layer, "Närmaste station:");
  layer_add_child(window_layer, text_layer_get_layer(s_title_layer));
}

static void prv_window_unload(Window *window) {
  text_layer_destroy(s_title_layer);
  text_layer_destroy(s_text_layer);
}

static void recived_handler(DictionaryIterator * iter, void *ctx) {
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Recived message");
  Tuple *station = dict_find(iter, MESSAGE_KEY_Station);
  if(station){
    APP_LOG(APP_LOG_LEVEL_DEBUG, "Parsed station");
    text_layer_set_text(s_text_layer, station->value->cstring);
  }
}

static void failed_recived_handler(AppMessageResult result, void* ctx) {
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Failed to recive message");
}

static void sent_handler(DictionaryIterator * iter, void *ctx) {
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Sent message");
}

static void failed_sent_handler(DictionaryIterator * iter, AppMessageResult result, void *ctx) {
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Failed to send message");
}

static void prv_init(void) {
  s_window = window_create();
  window_set_click_config_provider(s_window, prv_click_config_provider);
  window_set_window_handlers(s_window, (WindowHandlers) {
    .load = prv_window_load,
    .unload = prv_window_unload,
  });
  const bool animated = true;
  window_stack_push(s_window, animated);

  app_message_register_inbox_received(recived_handler);
  app_message_register_inbox_dropped(failed_recived_handler);
  app_message_register_outbox_sent(sent_handler);
  app_message_register_outbox_failed(failed_sent_handler);
  app_message_open(128,128);

}

static void prv_deinit(void) {
  window_destroy(s_window);
}

int main(void) {
  prv_init();

  APP_LOG(APP_LOG_LEVEL_DEBUG, "Done initializing, pushed window: %p", s_window);

  app_event_loop();
  prv_deinit();
}
