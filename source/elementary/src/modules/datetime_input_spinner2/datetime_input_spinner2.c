#ifdef HAVE_CONFIG_H
#include "elementary_config.h"
#endif

#include <Elementary.h>
#include "elm_priv.h"
#include <unicode/udat.h>
#include <unicode/ustring.h>

#define DATETIME_FIELD_COUNT            6
#define FIELD_FORMAT_LEN                3
#define BUFF_SIZE                       100
#define STRUCT_TM_YEAR_BASE_VALUE       1900
#define STRUCT_TM_MONTH_BASE_VALUE      1
#define STRUCT_TM_TIME_12HRS_MAX_VALUE  12
#define DATETIME_LOCALE_LENGTH_MAX      32
#define DATETIME_BOX_PADDING_HIVE       13
#define DATETIME_BOX_PADDING_VOLT       6

typedef struct _Input_Spinner_Module_Data Input_Spinner_Module_Data;

struct _Input_Spinner_Module_Data
{
   Elm_Datetime_Module_Data mod_data;
   Evas_Object *field_obj[DATETIME_FIELD_COUNT];
   Evas_Object *am_button, *pm_button;
   Eina_Bool field_status[DATETIME_FIELD_COUNT];
   Eina_Bool is_pm;
   Eina_Bool is_timepicker;
   Eina_Bool is_init;
   Eina_Bool is_month_changed;
   int pre_decimal_month;
   const char *pre_str_value;
   char user_locale[DATETIME_LOCALE_LENGTH_MAX];
};

static void _ampm_clicked_cb(void *data, Evas_Object *obj, void *event_info EINA_UNUSED);

EAPI Evas_Object *
field_create(Elm_Datetime_Module_Data *module_data, Elm_Datetime_Field_Type field_type);

static void
_field_value_set(struct tm *tim, Elm_Datetime_Field_Type  field_type, int val)
{
   if (field_type >= DATETIME_FIELD_COUNT - 1) return;

   int *timearr[]= { &tim->tm_year, &tim->tm_mon, &tim->tm_mday, &tim->tm_hour, &tim->tm_min };
   *timearr[field_type] = val;
}

static void
_fields_visible_set(Input_Spinner_Module_Data *layout_mod)
{
   Evas_Object *datetime;

   if (!layout_mod) return;
   datetime = layout_mod->mod_data.base;

   if (layout_mod->is_timepicker)
     {
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_YEAR, EINA_FALSE);
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_MONTH, EINA_FALSE);
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_DATE, EINA_FALSE);

        elm_datetime_field_visible_set(datetime, ELM_DATETIME_HOUR, EINA_TRUE);
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_MINUTE, EINA_TRUE);
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_AMPM, EINA_TRUE);
     }
   else
     {
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_YEAR, EINA_TRUE);
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_MONTH, EINA_TRUE);
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_DATE, EINA_TRUE);

        elm_datetime_field_visible_set(datetime, ELM_DATETIME_HOUR, EINA_FALSE);
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_MINUTE, EINA_FALSE);
        elm_datetime_field_visible_set(datetime, ELM_DATETIME_AMPM, EINA_FALSE);
     }
}

static void
_field_toggle_to_next_location(Input_Spinner_Module_Data *layout_mod, Evas_Object *spinner)
{
   Evas_Object *spinner_next = NULL;
   Eina_List *fields, *l;

   fields = layout_mod->mod_data.fields_sorted_get(layout_mod->mod_data.base);
   l = eina_list_data_find_list(fields, spinner);
   if (l)
     {
        if (eina_list_next(l))
          spinner_next = eina_list_data_get(eina_list_next(l));
        else
          spinner_next =  eina_list_data_get(fields);
     }

   if (spinner_next)
     {
        elm_layout_signal_emit(spinner, "elm,action,entry,toggle", "elm");
        edje_object_message_signal_process(elm_layout_edje_get(spinner));
        elm_layout_signal_emit(spinner_next, "elm,action,entry,toggle", "elm");
     }
}

char *
_text_insert(const char *text, const char *input, int pos)
{
   char *result;
   int text_len, input_len;

   text_len = strlen(text);
   input_len = strlen(input);
   result = (char *)calloc(text_len + input_len + 1,  sizeof(char));

   strncpy(result, text, pos);
   strcpy(result + pos, input);
   strcpy(result + pos + input_len, text + pos);

   return result;
}

static void
_year_validity_checking_filter(void *data, Evas_Object *obj, char **text)
{
   Input_Spinner_Module_Data *layout_mod;
   char *new_str, *insert;
   int min, max, val;
   const char *curr_str, *fmt;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   if (!(*text) || !strcmp(*text, "")) return;

   curr_str = elm_object_text_get(obj);
   if (!curr_str || strlen(curr_str) < 3) return;

   insert = *text;
   new_str = _text_insert(curr_str, insert, elm_entry_cursor_pos_get(obj));
   if (!new_str) return;

   val = atoi(new_str);

   layout_mod->mod_data.field_limit_get(layout_mod->mod_data.base, ELM_DATETIME_YEAR, &min, &max);

   min += STRUCT_TM_YEAR_BASE_VALUE;
   max += STRUCT_TM_YEAR_BASE_VALUE;

   if (((val >= min) && (val <= max)) || val == 0)
     elm_entry_cursor_end_set(obj);
   else
     *insert = 0;

   free(new_str);
}

static void
_month_validity_checking_filter(void *data, Evas_Object *obj, char **text)
{
   Input_Spinner_Module_Data *layout_mod;
   char *new_str, *insert;
   const char *fmt;
   double min, max;
   int val, len, loc = 0;
   const char *curr_str;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   if (!(*text) || !strcmp(*text, "")) return;

   fmt = layout_mod->mod_data.field_format_get(layout_mod->mod_data.base, ELM_DATETIME_MONTH);

   if (strcmp(fmt, "%m"))
     {
        elm_entry_entry_set(obj, ""); //clear entry first in case of abbreviated month name
        curr_str = elm_object_text_get(obj);
        if (!curr_str) return;
     }
   else
     {
        curr_str = elm_object_text_get(obj);
        if (!curr_str) return;

         if (!strcmp(*text, "1") || !strcmp(*text, "0"))
           len = strlen(curr_str);
         else
           len = strlen(*text);

         if (len < 1) return;
     }

   insert = *text;
   new_str = _text_insert(curr_str, insert, elm_entry_cursor_pos_get(obj));
   if (!new_str) return;

   val = atoi(new_str);

   elm_spinner_min_max_get(layout_mod->field_obj[ELM_DATETIME_MONTH], &min, &max);

   if (((val >= min) && (val <= max)) || val == 0)
     {
        layout_mod->is_month_changed = EINA_TRUE;

        elm_entry_entry_set(obj, new_str);
        elm_entry_cursor_end_set(obj);

        layout_mod->mod_data.field_location_get(layout_mod->mod_data.base, ELM_DATETIME_MONTH, &loc);
        if (loc != 2)
          _field_toggle_to_next_location(layout_mod, layout_mod->field_obj[ELM_DATETIME_MONTH]);
     }

   *insert = 0;

   free(new_str);
}

static void
_date_validity_checking_filter(void *data, Evas_Object *obj, char **text)
{
   Input_Spinner_Module_Data *layout_mod;
   char *new_str, *insert;
   int val;
   const char *curr_str;
   double min, max;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   if (!(*text) || !strcmp(*text, "")) return;

   curr_str = elm_object_text_get(obj);
   if (!curr_str || strlen(curr_str) < 1) return;

   insert = *text;
   new_str = _text_insert(curr_str, insert, elm_entry_cursor_pos_get(obj));
   if (!new_str) return;

   val = atoi(new_str);

   elm_spinner_min_max_get(layout_mod->field_obj[ELM_DATETIME_DATE], &min, &max);

   if (((val >= min) && (val <= max)) || val == 0)
     elm_entry_cursor_end_set(obj);
   else
     *insert = 0;

   free(new_str);
}

static void
_hour_validity_checking_filter(void *data, Evas_Object *obj, char **text)
{
   Input_Spinner_Module_Data *layout_mod;
   Eina_Bool is_12hr_fmt;
   char *new_str, *insert;
   int val, len;
   const char *curr_str;
   double min, max;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   if (!(*text) || !strcmp(*text, "")) return;

   curr_str = elm_object_text_get(obj);
   if (!curr_str) return;

   if (layout_mod->mod_data.field_location_get(layout_mod->mod_data.base, ELM_DATETIME_AMPM, NULL))
     is_12hr_fmt = EINA_TRUE;
   else
     is_12hr_fmt = EINA_FALSE;

   if ((is_12hr_fmt && (!strcmp(*text, "1") || !strcmp(*text, "0"))) ||
       (!is_12hr_fmt && (!strcmp(*text, "1") || !strcmp(*text, "2") || !strcmp(*text, "0"))))
     len = strlen(curr_str);
   else
     len = strlen(*text);

   if (len < 1) return;

   insert = *text;
   new_str = _text_insert(curr_str, insert, elm_entry_cursor_pos_get(obj));
   if (!new_str) return;

   val = atoi(new_str);

   if (is_12hr_fmt)
     {
        if (val > STRUCT_TM_TIME_12HRS_MAX_VALUE)
          {
             *insert = 0;
             free(new_str);
             return;
          }
        else if (val == 0)
          sprintf(new_str, "%d", STRUCT_TM_TIME_12HRS_MAX_VALUE);
     }

   elm_spinner_min_max_get(layout_mod->field_obj[ELM_DATETIME_HOUR], &min, &max);

   if ((val >= min) && (val <= max))
     {
        elm_entry_entry_set(obj, new_str);
        elm_entry_cursor_end_set(obj);

        _field_toggle_to_next_location(layout_mod, layout_mod->field_obj[ELM_DATETIME_HOUR]);
     }

   *insert = 0;

    free(new_str);
}

static void
_minute_validity_checking_filter(void *data, Evas_Object *obj, char **text)
{
   Input_Spinner_Module_Data *layout_mod;
   char *new_str, *insert;
   int val;
   double min, max;
   const char *curr_str;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   if (!(*text) || !strcmp(*text, "")) return;

   curr_str = elm_object_text_get(obj);
   if (!curr_str || strlen(curr_str) < 1) return;

   insert = *text;
   new_str = _text_insert(curr_str, insert, elm_entry_cursor_pos_get(obj));
   if (!new_str) return;

   val = atoi(new_str);

   elm_spinner_min_max_get(layout_mod->field_obj[ELM_DATETIME_MINUTE], &min, &max);

   if ((val >= min) && (val <= max))
     elm_entry_cursor_end_set(obj);
   else
     *insert = 0;

   free(new_str);
}

static void
_picker_layout_adjust(Input_Spinner_Module_Data *layout_mod)
{
   int loc = -1;

   if (!layout_mod) return;
   if (!layout_mod->is_timepicker) return;

   if (layout_mod->mod_data.field_location_get(layout_mod->mod_data.base, ELM_DATETIME_AMPM, &loc))
     elm_layout_signal_emit(layout_mod->mod_data.base, "elm,state,ampm,visible", "elm");
   else
     elm_layout_signal_emit(layout_mod->mod_data.base, "elm,state,ampm,invisible", "elm");

   if (loc == 5)
     {
        elm_object_signal_emit(layout_mod->mod_data.base, "elm,state,field3,colon,visible", "elm");
        elm_object_signal_emit(layout_mod->mod_data.base, "elm,state,field4,colon,invisible", "elm");
     }
   else
     {
        elm_object_signal_emit(layout_mod->mod_data.base, "elm,state,field4,colon,visible", "elm");
        elm_object_signal_emit(layout_mod->mod_data.base, "elm,state,field3,colon,invisible", "elm");
     }

   edje_object_message_signal_process(elm_layout_edje_get(layout_mod->mod_data.base));
}

static void
_widget_theme_changed_cb(void *data, Evas_Object *obj, void *event_info EINA_UNUSED)
{
   Input_Spinner_Module_Data *layout_mod;
   Evas_Object *widget;
   Evas_Object *field_obj;
   const char *style;
   int loc;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   style = elm_object_style_get(obj);
   widget = layout_mod->mod_data.base;

   if (!strcmp(style, "time_layout") || !strcmp(style, "time_layout_24hr") || !strcmp(style, "timepicker_layout"))
     {
        layout_mod->is_timepicker = EINA_TRUE;

        if (!layout_mod->field_obj[ELM_DATETIME_HOUR])
          {
             field_obj = field_create(layout_mod, ELM_DATETIME_HOUR);
             layout_mod->mod_data.field_set(widget, ELM_DATETIME_HOUR, field_obj);
          }

        if (!layout_mod->field_obj[ELM_DATETIME_MINUTE])
          {
             field_obj = field_create(layout_mod, ELM_DATETIME_MINUTE);
             layout_mod->mod_data.field_set(widget, ELM_DATETIME_MINUTE, field_obj);
          }

        if (!strcmp(style, "time_layout") || !strcmp(style, "timepicker_layout"))
          {
             if (!layout_mod->field_obj[ELM_DATETIME_AMPM])
               {
                  field_obj = field_create(layout_mod, ELM_DATETIME_AMPM);
                  layout_mod->mod_data.field_set(widget, ELM_DATETIME_AMPM, field_obj);
               }
          }

        _picker_layout_adjust(layout_mod);
     }
   else
     {
        layout_mod->is_timepicker = EINA_FALSE;
        if (!layout_mod->field_obj[ELM_DATETIME_YEAR])
          {
             field_obj = field_create(layout_mod, ELM_DATETIME_YEAR);
             layout_mod->mod_data.field_set(widget, ELM_DATETIME_YEAR, field_obj);
          }

        if (!layout_mod->field_obj[ELM_DATETIME_MONTH])
          {
             field_obj = field_create(layout_mod, ELM_DATETIME_MONTH);
             layout_mod->mod_data.field_set(widget, ELM_DATETIME_MONTH, field_obj);
          }

        if (!layout_mod->field_obj[ELM_DATETIME_DATE])
          {
             field_obj = field_create(layout_mod, ELM_DATETIME_DATE);
             layout_mod->mod_data.field_set(widget, ELM_DATETIME_DATE, field_obj);
          }
     }

   _fields_visible_set(layout_mod);
}

static void
_spinner_changed_cb(void *data, Evas_Object *obj, void *event_info EINA_UNUSED)
{
   Input_Spinner_Module_Data *layout_mod;
   Elm_Datetime_Field_Type  field_type;
   Evas_Object *entry;
   struct tm tim;
   int value;
   const char *fmt;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;
   if (!layout_mod->is_init) return;

   field_type = (Elm_Datetime_Field_Type )evas_object_data_get(obj, "_field_type");

   value =  elm_spinner_value_get(obj);
   elm_datetime_value_get(layout_mod->mod_data.base, &tim);

   if (field_type == ELM_DATETIME_YEAR)
     value -=  1900;
   else if (field_type == ELM_DATETIME_MONTH)
     value -= 1;
   else if (field_type == ELM_DATETIME_HOUR &&
           layout_mod->mod_data.field_location_get(layout_mod->mod_data.base, ELM_DATETIME_AMPM, NULL))
     {
        entry = elm_object_part_content_get(obj, "elm.swallow.entry");
        if (elm_widget_focus_get(entry))
          {
             if (layout_mod->is_pm && value >= 0 && value < STRUCT_TM_TIME_12HRS_MAX_VALUE)
               value += STRUCT_TM_TIME_12HRS_MAX_VALUE;
             else if  (!layout_mod->is_pm && value == STRUCT_TM_TIME_12HRS_MAX_VALUE)
               value = 0;
          }
     }

   _field_value_set(&tim, field_type, value);

   elm_datetime_value_set(layout_mod->mod_data.base, &tim);
}

static void
_spinner_entry_changed_cb(void *data, Evas_Object *obj, void *event_info)
{
   Input_Spinner_Module_Data *layout_mod;
   char *str;
   int len, max_len, loc = 0;
   double min, max;
   Elm_Datetime_Field_Type  field_type;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   str = event_info;
   len = strlen(str);
   field_type = (Elm_Datetime_Field_Type )evas_object_data_get(obj, "_field_type");

   if (field_type == ELM_DATETIME_MONTH || field_type == ELM_DATETIME_HOUR) return;
   elm_spinner_min_max_get(obj, &min, &max);
   max_len = log10(abs(max)) + 1;

   if (max_len == len)
     {
        if (!layout_mod->is_timepicker)
          {
             layout_mod->mod_data.field_location_get(layout_mod->mod_data.base, field_type, &loc);
             if (loc != 2)
               _field_toggle_to_next_location(layout_mod, obj);
          }
     }
}

static void
_spinner_entry_apply_cb(void *data, Evas_Object *obj, void *event_info)
{
   Input_Spinner_Module_Data *layout_mod;
   Elm_Datetime_Field_Type  field_type;
   Evas_Object *entry;
   double *value;
   const char *curr_str, *fmt;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   value = event_info;
   field_type = (Elm_Datetime_Field_Type )evas_object_data_get(obj, "_field_type");

   entry = elm_object_part_content_get(obj, "elm.swallow.entry");
   curr_str = elm_object_text_get(entry);
   if (!curr_str || strlen(curr_str) < 1)
     {
        if (field_type == ELM_DATETIME_MONTH)
          *value = layout_mod->pre_decimal_month;
        else
          *value = atoi(layout_mod->pre_str_value);
     }
   else if (field_type == ELM_DATETIME_MONTH && !layout_mod->is_month_changed)
     {
        fmt = layout_mod->mod_data.field_format_get(layout_mod->mod_data.base, ELM_DATETIME_MONTH);
        if (strcmp(fmt, "%m"))
          *value = layout_mod->pre_decimal_month;
     }
}

static void
_entry_focused_cb(void *data, Evas_Object *obj, void *event_info EINA_UNUSED)
{
   Input_Spinner_Module_Data *layout_mod;
   Evas_Object *entry;
   int value;
   const char *str_value, *fmt;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_MONTH],
                                       "elm.swallow.entry");
   if (obj == entry)
     {
        layout_mod->is_month_changed = EINA_FALSE;

        value = (int)elm_spinner_value_get(layout_mod->field_obj[ELM_DATETIME_MONTH]);
        str_value = elm_spinner_special_value_get(layout_mod->field_obj[ELM_DATETIME_MONTH], value);
        if (str_value)
          elm_object_text_set(obj, str_value);

        layout_mod->pre_decimal_month = value;
     }

   entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_HOUR],
                                       "elm.swallow.entry");
   if (obj == entry)
     {
        value = (int)elm_spinner_value_get(layout_mod->field_obj[ELM_DATETIME_HOUR]);
        str_value = elm_spinner_special_value_get(layout_mod->field_obj[ELM_DATETIME_HOUR], value);
        if (str_value)
          elm_object_text_set(obj, str_value);
     }

   entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_MINUTE],
                                       "elm.swallow.entry");
   if (obj == entry)
     {
        value = (int)elm_spinner_value_get(layout_mod->field_obj[ELM_DATETIME_MINUTE]);
        str_value = elm_spinner_special_value_get(layout_mod->field_obj[ELM_DATETIME_MINUTE], value);
        if (str_value)
          elm_object_text_set(obj, str_value);
     }

   entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_YEAR],
                                       "elm.swallow.entry");
   if (obj == entry)
     {
        value = (int)elm_spinner_value_get(layout_mod->field_obj[ELM_DATETIME_YEAR]);
        str_value = elm_spinner_special_value_get(layout_mod->field_obj[ELM_DATETIME_YEAR], value);
        if (str_value)
          elm_object_text_set(obj, str_value);
     }

   entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_DATE],
                                       "elm.swallow.entry");
   if (obj == entry)
     {
        value = (int)elm_spinner_value_get(layout_mod->field_obj[ELM_DATETIME_DATE]);
        str_value = elm_spinner_special_value_get(layout_mod->field_obj[ELM_DATETIME_DATE], value);
        if (str_value)
          elm_object_text_set(obj, str_value);
     }

   layout_mod->pre_str_value = elm_object_text_get(obj);
}

static void
_entry_unfocused_cb(void *data, Evas_Object *obj, void *event_info EINA_UNUSED)
{
   Input_Spinner_Module_Data *layout_mod;
   Evas_Object *entry;
   int value;
   char buf[BUFF_SIZE];
   const char *curr_str, *fmt;
   const int hour12_min_value = 1;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_MONTH],
                                       "elm.swallow.entry");
   if (obj == entry && layout_mod->is_month_changed)
     {
        fmt = layout_mod->mod_data.field_format_get(layout_mod->mod_data.base, ELM_DATETIME_MONTH);
        if (strcmp(fmt, "%m"))
          {
             value = (int)elm_spinner_value_get(layout_mod->field_obj[ELM_DATETIME_MONTH]);
             snprintf(buf, sizeof(buf), "%d", value);
             elm_object_text_set(obj, buf);
          }
     }

   entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_HOUR],
                                         "elm.swallow.entry");
   // Below code is to prevent automatic toggling of am/pm.
   if (obj == entry &&
      layout_mod->mod_data.field_location_get(layout_mod->mod_data.base, ELM_DATETIME_AMPM, NULL))
     {
        value = atoi(elm_object_text_get(obj));
        if (value != hour12_min_value)
          {
             value = (int)elm_spinner_value_get(layout_mod->field_obj[ELM_DATETIME_HOUR]);
             snprintf(buf, sizeof(buf), "%d", value);
             elm_object_text_set(obj, buf);
          }
        else
          {
             // Special handling when the hour in entry is 1
             if (layout_mod->is_pm)
               {
                  value += STRUCT_TM_TIME_12HRS_MAX_VALUE;
                  snprintf(buf, sizeof(buf), "%d", value);
                  elm_object_text_set(obj, buf);
               }
          }
     }
}

static void
_entry_activated_cb(void *data, Evas_Object *obj, void *event_info EINA_UNUSED)
{
   Input_Spinner_Module_Data *layout_mod;
   Evas_Object *entry;
   int idx;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   if (layout_mod->is_timepicker)
     {
        entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_HOUR], "elm.swallow.entry");
        if (obj == entry)
          _field_toggle_to_next_location(layout_mod, layout_mod->field_obj[ELM_DATETIME_HOUR]);
     }
   else
     {
        for (idx = 0; idx <= ELM_DATETIME_DATE; idx++)
         {
            entry = elm_object_part_content_get(layout_mod->field_obj[idx], "elm.swallow.entry");
            if (obj == entry)
              {
                 if (elm_entry_input_panel_return_key_type_get(obj) == ELM_INPUT_PANEL_RETURN_KEY_TYPE_NEXT)
                   _field_toggle_to_next_location(layout_mod, layout_mod->field_obj[idx]);

                 return;
              }
         }
     }
}

static void
_spinner_entry_show_cb(void *data, Evas_Object *obj, void *event_info EINA_UNUSED)
{
   Input_Spinner_Module_Data *layout_mod;
   Elm_Datetime_Field_Type  field_type;
   Evas_Object *entry;
   static Elm_Entry_Filter_Accept_Set digits_filter_data;
   static Elm_Entry_Filter_Limit_Size limit_filter_data;
   int loc = 0;
   const char *fmt;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   entry = elm_object_part_content_get(obj, "elm.swallow.entry");
   if (!entry) return;

   field_type = (Elm_Datetime_Field_Type )evas_object_data_get(obj, "_field_type");

   /*Please note that only date time format is supported not time date as per config.*/
   if (!layout_mod->field_status[field_type])
     {
        evas_object_smart_callback_add(entry, "activated", _entry_activated_cb, layout_mod);
        evas_object_smart_callback_add(entry, "focused", _entry_focused_cb, layout_mod);
        evas_object_smart_callback_add(entry, "unfocused", _entry_unfocused_cb, layout_mod);

        switch (field_type)
          {
             case ELM_DATETIME_YEAR:
               elm_entry_input_panel_layout_set(entry, ELM_INPUT_PANEL_LAYOUT_DATETIME);
               elm_entry_markup_filter_append(entry, _year_validity_checking_filter, layout_mod);
               break;

             case ELM_DATETIME_MONTH:
               digits_filter_data.accepted = "0123456789";
               digits_filter_data.rejected = NULL;
               limit_filter_data.max_char_count = 2; //Month's string(3) + (2)(max digits)
               limit_filter_data.max_byte_count = 0;
               elm_entry_markup_filter_prepend(entry, elm_entry_filter_accept_set, &digits_filter_data);
               elm_entry_markup_filter_prepend(entry, elm_entry_filter_limit_size, &limit_filter_data);
               elm_entry_markup_filter_prepend(entry, _month_validity_checking_filter, layout_mod);
               break;

             case ELM_DATETIME_DATE:
               elm_entry_input_panel_layout_set(entry, ELM_INPUT_PANEL_LAYOUT_DATETIME);
               elm_entry_markup_filter_append(entry, _date_validity_checking_filter, layout_mod);
               break;

             case ELM_DATETIME_HOUR:
               elm_entry_markup_filter_append(entry, _hour_validity_checking_filter, layout_mod);
               elm_entry_input_panel_layout_set(entry, ELM_INPUT_PANEL_LAYOUT_DATETIME);
               elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_NEXT);
               break;

             case ELM_DATETIME_MINUTE:
               elm_entry_markup_filter_append(entry, _minute_validity_checking_filter, layout_mod);
               elm_entry_input_panel_layout_set(entry, ELM_INPUT_PANEL_LAYOUT_DATETIME);
               elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_DONE);
               break;

             default:
               ERR("the default case is not allowed");
               break;
          }

        layout_mod->field_status[field_type] = EINA_TRUE;
     }

   layout_mod->mod_data.field_location_get(layout_mod->mod_data.base, field_type, &loc);

   switch (field_type)
     {
        case ELM_DATETIME_YEAR:
           if (loc == 2)
             elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_DONE);
           else
             elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_NEXT);
           break;

         case ELM_DATETIME_MONTH:
           fmt = layout_mod->mod_data.field_format_get(layout_mod->mod_data.base, field_type);
           if (strcmp(fmt, "%m"))
             elm_entry_input_panel_layout_set(entry, ELM_INPUT_PANEL_LAYOUT_MONTH);
           else
             {
                elm_entry_input_panel_layout_set(entry, ELM_INPUT_PANEL_LAYOUT_DATETIME);

                if (loc == 2)
                  elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_DONE);
                else
                  elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_NEXT);
             }
           break;

         case ELM_DATETIME_DATE:
           if (loc == 2)
             elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_DONE);
           else
             elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_NEXT);
           break;

         default:
           break;
      }
}

static void
_ampm_clicked_cb(void *data, Evas_Object *obj, void *event_info EINA_UNUSED)
{
   Input_Spinner_Module_Data *layout_mod;
   struct tm curr_time;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   elm_datetime_value_get(layout_mod->mod_data.base, &curr_time);

   if (curr_time.tm_hour >= 12 && obj == layout_mod->am_button)
     curr_time.tm_hour -= 12;
   else if (curr_time.tm_hour < 12 && obj == layout_mod->pm_button)
     curr_time.tm_hour += 12;
   else
     return;

   elm_datetime_value_set(layout_mod->mod_data.base, &curr_time);
}

static void
_access_set(Evas_Object *ob EINA_UNUSED, Elm_Datetime_Field_Type field_type EINA_UNUSED)
{
/*
   char *type = NULL;

   switch (field_type)
     {
        case ELM_DATETIME_YEAR:
          type = "datetime field, year";
          break;

        case ELM_DATETIME_MONTH:
          type = "datetime field, month";
          break;

        case ELM_DATETIME_DATE:
          type = "datetime field, date";
          break;

        case ELM_DATETIME_HOUR:
          type = "datetime field, hour";
          break;

        case ELM_DATETIME_MINUTE:
          type = "datetime field, minute";
          break;

        case ELM_DATETIME_AMPM:
          type = "datetime field, AM/PM";
          break;

        default:
          break;
     }

   _elm_access_text_set(_elm_access_info_get(obj), ELM_ACCESS_TYPE, type);
   _elm_access_callback_set(_elm_access_info_get(obj), ELM_ACCESS_STATE, NULL, NULL);

*/
}

static void
_special_value_add(Input_Spinner_Module_Data *layout_mod, Evas_Object *obj)
{
   Elm_Datetime_Field_Type field_type;
   struct tm curr_time;
   const char *fmt;
   char *locale_tmp, *p;
   char buf[BUFF_SIZE];
   char locale[BUFF_SIZE];
   int val;
   UDate date;
   UDateFormat *dt_formatter;
   UErrorCode status = U_ZERO_ERROR;
   UChar result[BUFF_SIZE];
   UChar pattern[BUFF_SIZE];
   UChar ufield[BUFF_SIZE];
   UCalendar *calendar;
   int32_t pos = 0;

   if (!layout_mod || !obj) return;

   if (strlen(layout_mod->user_locale) == 0)
     locale_tmp = setlocale(LC_TIME, NULL);
   else
     locale_tmp = layout_mod->user_locale;

   snprintf(locale, sizeof(locale), "%s", locale_tmp);
   if (locale[0] != '\0')
     {
        p = strchr(locale, '.');
        if (p) *p = 0;
     }

   elm_datetime_value_get(layout_mod->mod_data.base, &curr_time);
   field_type = (Elm_Datetime_Field_Type )evas_object_data_get(obj, "_field_type");
   fmt = layout_mod->mod_data.field_format_get(layout_mod->mod_data.base, field_type);

   switch (field_type)
     {
        case ELM_DATETIME_YEAR:
          if (!strcmp(fmt, "%y"))
            u_uastrcpy(pattern, "yy");
          else
            u_uastrcpy(pattern, "yyyy");

          val = STRUCT_TM_YEAR_BASE_VALUE + curr_time.tm_year;
          break;

        case ELM_DATETIME_MONTH:
          if (!strcmp(fmt, "%m"))
            u_uastrcpy(pattern, "MM");
          else if (!strcmp(fmt, "%B"))
            u_uastrcpy(pattern, "MMMM");
          else
            u_uastrcpy(pattern, "MMM");

          val = STRUCT_TM_MONTH_BASE_VALUE + curr_time.tm_mon;
          break;

        case ELM_DATETIME_DATE:
          if (!strcmp(fmt, "%e"))
            u_uastrcpy(pattern, "d");
          else
            u_uastrcpy(pattern, "dd");

          val = curr_time.tm_mday;
          break;

        case ELM_DATETIME_HOUR:
          if (!strcmp(fmt, "%l"))
            {
               if (!strcmp(locale,"ja_JP"))
                 u_uastrcpy(pattern, "K");
               else
                 u_uastrcpy(pattern, "h");
            }
          else if (!strcmp(fmt, "%I"))
            {
               if (!strcmp(locale,"ja_JP"))
                 u_uastrcpy(pattern, "KK");
               else
                 u_uastrcpy(pattern, "hh");
            }
          else if (!strcmp(fmt, "%k"))
            u_uastrcpy(pattern, "H");
          else
            u_uastrcpy(pattern, "HH");

          val = curr_time.tm_hour;
          break;

        case ELM_DATETIME_MINUTE:
          u_uastrcpy(pattern, "mm");

          val = curr_time.tm_min;
          break;

        default:
          printf("the default case is not allowed\n");
          return;
     }

   snprintf(buf, sizeof(buf), "%d", val);
   u_uastrcpy(ufield, buf);

   calendar = ucal_open(NULL, -1, locale, UCAL_GREGORIAN, &status);
   ucal_clear(calendar);

   dt_formatter = udat_open(UDAT_IGNORE, UDAT_IGNORE, locale, NULL, -1, pattern, -1, &status);
   udat_parseCalendar(dt_formatter, calendar, ufield, sizeof(ufield), &pos, &status);
   date = ucal_getMillis(calendar, &status);
   ucal_close(calendar);

   udat_format(dt_formatter, date, result, sizeof(result), NULL, &status);
   udat_close(dt_formatter);
   u_austrcpy(buf, result);

   elm_spinner_special_value_add(layout_mod->field_obj[field_type], val, buf);
}

static void
_ampm_text_set(Input_Spinner_Module_Data *layout_mod)
{
   struct tm curr_time;
   const char *fmt;
   char locale[32] = {0,};
   char *locale_tmp, *p;
   char buf[BUFF_SIZE];
   int idx;
   UDate date;
   UDateFormat *dt_formatter;
   UErrorCode status = U_ZERO_ERROR;
   UChar result[BUFF_SIZE];
   UChar pattern[BUFF_SIZE];
   UCalendar *calendar;

   if (!layout_mod) return;

   if (strlen(layout_mod->user_locale) == 0)
     locale_tmp = setlocale(LC_TIME, NULL);
   else
     locale_tmp = layout_mod->user_locale;

   snprintf(locale, sizeof(locale), "%s", locale_tmp);
   if (locale[0] != '\0')
     {
        p = strchr(locale, '.');
        if (p) *p = 0;
     }

   elm_datetime_value_get(layout_mod->mod_data.base, &curr_time);
   fmt = layout_mod->mod_data.field_format_get(layout_mod->mod_data.base, ELM_DATETIME_AMPM);

   calendar = ucal_open(NULL, -1, locale, UCAL_GREGORIAN, &status);
   ucal_clear(calendar);
   ucal_setDateTime(calendar, STRUCT_TM_YEAR_BASE_VALUE + curr_time.tm_year, UCAL_JANUARY + curr_time.tm_mon,
      curr_time.tm_mday, 0, curr_time.tm_min, 0, &status);
   date = ucal_getMillis(calendar, &status);
   ucal_close(calendar);

   u_uastrcpy(pattern, "a");
   dt_formatter = udat_open(UDAT_IGNORE, UDAT_IGNORE, locale, NULL, -1, pattern, -1, &status);
   udat_format(dt_formatter, date, result, sizeof(result), NULL, &status);
   u_austrcpy(buf, result);

   if (u_strlen(result) >= 4 && strcmp(buf, "a.m.")) strcpy(buf, "AM");
   if (!strcmp(fmt, "%P"))
     for (idx = 0; idx < strlen(buf); idx++)
       buf[idx] = tolower(buf[idx]);
   elm_object_text_set(layout_mod->am_button, buf);

   date += STRUCT_TM_TIME_12HRS_MAX_VALUE * 60 * 60 * 1000;
   udat_format(dt_formatter, date, result, sizeof(result), NULL, &status);
   u_austrcpy(buf, result);
   udat_close(dt_formatter);

   if (u_strlen(result) >= 4 && strcmp(buf, "p.m.")) strcpy(buf, "PM");
   if (!strcmp(fmt, "%P"))
     for (idx = 0; idx < strlen(buf); idx++)
       buf[idx] = tolower(buf[idx]);
   elm_object_text_set(layout_mod->pm_button, buf);
}

static void
_locale_changed_cb(void *data, Evas_Object *obj, void *event_info)
{
   Input_Spinner_Module_Data *layout_mod;
   const char *locale;
   int idx;
   Eina_Bool ret;

   layout_mod = (Input_Spinner_Module_Data *)data;
   if (!layout_mod) return;

   locale = event_info;
   strcpy(layout_mod->user_locale, locale);

   for (idx = 0; idx < DATETIME_FIELD_COUNT; idx++)
     {
        ret = layout_mod->mod_data.field_location_get(obj, idx, NULL);
        if (ret)
          field_value_display((Elm_Datetime_Module_Data*)layout_mod, layout_mod->field_obj[idx]);
     }
}

static void
_field_title_string_set(Evas_Object *field, Elm_Datetime_Field_Type type)
{
   switch(type)
     {
      case ELM_DATETIME_YEAR:
        elm_object_domain_translatable_part_text_set(field, "elm.text", PACKAGE, E_("WDS_ST_OPT_YEAR_ABB"));
        break;

      case ELM_DATETIME_MONTH:
        elm_object_domain_translatable_part_text_set(field, "elm.text", PACKAGE, E_("WDS_ST_OPT_MONTH_ABB"));
        break;

      case ELM_DATETIME_DATE:
        elm_object_domain_translatable_part_text_set(field, "elm.text", PACKAGE, E_("WDS_ST_OPT_DAY_ABB"));
        break;

      case ELM_DATETIME_HOUR:
        elm_object_domain_translatable_part_text_set(field, "elm.text", PACKAGE, E_("WDS_ST_HEADER_HR_ABB"));
        break;

      case ELM_DATETIME_MINUTE:
        elm_object_domain_translatable_part_text_set(field, "elm.text", PACKAGE, E_("WDS_ST_HEADER_MIN_ABB"));
        break;
     }
}

// module fucns for the specific module type
EAPI void
field_format_changed(Elm_Datetime_Module_Data *module_data, Evas_Object *obj)
{
   Input_Spinner_Module_Data *layout_mod;
   Elm_Datetime_Field_Type  field_type;
   Evas_Object *entry;
   int loc = 0;
   char buf[BUFF_SIZE] = {0};
   const char *fmt;

   layout_mod = (Input_Spinner_Module_Data *)module_data;
   if (!layout_mod || !obj) return;

   if (!layout_mod->is_init) layout_mod->is_init = EINA_TRUE;

   field_type = (Elm_Datetime_Field_Type )evas_object_data_get(obj, "_field_type");

   switch (field_type)
     {
        case ELM_DATETIME_MONTH:
          fmt = layout_mod->mod_data.field_format_get(layout_mod->mod_data.base, field_type);
          layout_mod->mod_data.field_location_get(layout_mod->mod_data.base, ELM_DATETIME_AMPM, &loc);
          snprintf(buf, sizeof(buf), "field%d", loc);

          entry = elm_object_part_content_get(layout_mod->field_obj[ELM_DATETIME_MONTH], buf);
          if (entry)
            {
               if (strcmp(fmt, "%m"))
                 elm_entry_input_panel_layout_set(entry, ELM_INPUT_PANEL_LAYOUT_MONTH);
               else
                 {
                    elm_entry_input_panel_layout_set(entry, ELM_INPUT_PANEL_LAYOUT_DATETIME);
                    if (loc == 2)
                      elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_DONE);
                    else
                      elm_entry_input_panel_return_key_type_set(entry, ELM_INPUT_PANEL_RETURN_KEY_TYPE_NEXT);
                 }
            }

          _field_title_string_set(obj, field_type);
          break;

        case ELM_DATETIME_AMPM:
          _picker_layout_adjust(layout_mod);
          break;

        default:
          _field_title_string_set(obj, field_type);
          break;
     }
}

EAPI void
field_value_display(Elm_Datetime_Module_Data *module_data, Evas_Object *obj)
{
   Input_Spinner_Module_Data *layout_mod;
   Elm_Datetime_Field_Type  field_type;
   int min, max;
   struct tm curr_time;
   char buf[BUFF_SIZE] = {0};
   const char *fmt;

   layout_mod = (Input_Spinner_Module_Data *)module_data;
   if (!layout_mod || !obj) return;

   elm_datetime_value_get(layout_mod->mod_data.base, &curr_time);

   field_type = (Elm_Datetime_Field_Type )evas_object_data_get(obj, "_field_type");
   fmt = layout_mod->mod_data.field_format_get(layout_mod->mod_data.base, field_type);

   switch (field_type)
     {
        case ELM_DATETIME_YEAR:
          if (layout_mod->is_timepicker) return;

          layout_mod->mod_data.field_limit_get(layout_mod->mod_data.base, ELM_DATETIME_YEAR, &min, &max);
          elm_spinner_min_max_set(obj, STRUCT_TM_YEAR_BASE_VALUE + min, STRUCT_TM_YEAR_BASE_VALUE + max);
          _special_value_add(layout_mod, obj);
          elm_spinner_value_set(obj, STRUCT_TM_YEAR_BASE_VALUE + curr_time.tm_year);
          break;

        case ELM_DATETIME_MONTH:
          if (layout_mod->is_timepicker) return;

          layout_mod->mod_data.field_limit_get(layout_mod->mod_data.base, ELM_DATETIME_MONTH, &min, &max);
          elm_spinner_min_max_set(obj, STRUCT_TM_MONTH_BASE_VALUE + min, STRUCT_TM_MONTH_BASE_VALUE + max);
          _special_value_add(layout_mod, obj);
          elm_spinner_value_set(obj, STRUCT_TM_MONTH_BASE_VALUE + curr_time.tm_mon);
          break;

        case ELM_DATETIME_DATE:
          if (layout_mod->is_timepicker) return;

          layout_mod->mod_data.field_limit_get(layout_mod->mod_data.base, ELM_DATETIME_DATE, &min, &max);
          elm_spinner_min_max_set(obj, min, max);
          _special_value_add(layout_mod, obj);
          elm_spinner_value_set(obj, curr_time.tm_mday);
          break;

        case ELM_DATETIME_HOUR:
          if (!layout_mod->is_timepicker) return;

          layout_mod->mod_data.field_limit_get(layout_mod->mod_data.base, ELM_DATETIME_HOUR, &min, &max);
          elm_spinner_min_max_set(obj, min, max);
          _special_value_add(layout_mod, obj);
          elm_spinner_value_set(obj, curr_time.tm_hour);
          break;

        case ELM_DATETIME_MINUTE:
          if (!layout_mod->is_timepicker) return;

          layout_mod->mod_data.field_limit_get(layout_mod->mod_data.base, ELM_DATETIME_MINUTE, &min, &max);
          elm_spinner_min_max_set(obj, min, max);
          _special_value_add(layout_mod, obj);
          elm_spinner_value_set(obj, curr_time.tm_min);
          break;

        case ELM_DATETIME_AMPM:
          if ((curr_time.tm_hour >= 0) && (curr_time.tm_hour < 12))
            layout_mod->is_pm = EINA_FALSE;
          else
            layout_mod->is_pm = EINA_TRUE;

          if (layout_mod->is_pm)
            {
               elm_layout_signal_emit(layout_mod->am_button, "elm,action,button,unselected", "elm");
               elm_layout_signal_emit(layout_mod->pm_button, "elm,action,button,selected", "elm");
            }
          else
            {
               elm_layout_signal_emit(layout_mod->am_button, "elm,action,button,selected", "elm");
               elm_layout_signal_emit(layout_mod->pm_button, "elm,action,button,unselected", "elm");
            }

          _ampm_text_set(layout_mod);
          break;

        default:
          ERR("the default case is not allowed");
          break;
     }
}

EAPI Evas_Object *
field_create(Elm_Datetime_Module_Data *module_data, Elm_Datetime_Field_Type field_type)
{
   Input_Spinner_Module_Data *layout_mod;
   Evas_Object *field_obj;
   Evas_Object *parent;
   char *style;

   layout_mod = (Input_Spinner_Module_Data *)module_data;
   if (!layout_mod) return NULL;
   if (layout_mod->field_obj[field_type]) return NULL;

   parent = elm_object_parent_widget_get(layout_mod->mod_data.base);
   style = (char *)evas_object_data_get(parent, "UXT_DATE_TIME_STYLE_ADD");
   if (style)
     {
        if (!strcmp(style, "time_layout") || !strcmp(style, "timepicker_layout"))
          {
             if (field_type < ELM_DATETIME_HOUR) return NULL;
          }
        else if (!strcmp(style, "time_layout_24hr"))
          {
             if (field_type < ELM_DATETIME_HOUR || field_type == ELM_DATETIME_AMPM) return NULL;
          }
        else
          {
             if (field_type > ELM_DATETIME_DATE) return NULL;
          }
     }

   if (field_type == ELM_DATETIME_AMPM)
     {
        field_obj = elm_box_add(layout_mod->mod_data.base);
        evas_object_size_hint_weight_set(field_obj, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
        evas_object_size_hint_align_set(field_obj, EVAS_HINT_FILL, EVAS_HINT_FILL);
#ifdef ELM_FEATURE_VOLT
        elm_box_horizontal_set(field_obj, EINA_TRUE);
        elm_box_padding_set(field_obj, ELM_SCALE_SIZE(DATETIME_BOX_PADDING_VOLT), 0.0);
#else
   #ifdef ELM_FEATURE_HIVE
        elm_box_padding_set(field_obj, 0.0, ELM_SCALE_SIZE(DATETIME_BOX_PADDING_HIVE));
   #else
        elm_box_padding_set(field_obj, 0.0, ELM_SCALE_SIZE(DATETIME_BOX_PADDING_HIVE));
   #endif
#endif

        evas_object_data_set(field_obj, "UXT_BUTTON_ADD", "datetime/ampm");
        layout_mod->am_button = elm_button_add(field_obj);
        evas_object_smart_callback_add(layout_mod->am_button, "clicked", _ampm_clicked_cb, layout_mod);
        evas_object_show(layout_mod->am_button);
        elm_box_pack_end(field_obj, layout_mod->am_button);

        evas_object_data_set(field_obj, "UXT_BUTTON_ADD", "datetime/ampm");
        layout_mod->pm_button = elm_button_add(field_obj);
        evas_object_smart_callback_add(layout_mod->pm_button, "clicked", _ampm_clicked_cb, layout_mod);
        evas_object_show(layout_mod->pm_button);
        elm_box_pack_end(field_obj, layout_mod->pm_button);
     }
   else
     {
       if (field_type < ELM_DATETIME_HOUR)
          evas_object_data_set(layout_mod->mod_data.base, "UXT_SPINNER_ADD", "date_picker");
        else
          evas_object_data_set(layout_mod->mod_data.base, "UXT_SPINNER_ADD", "time_picker");

       field_obj = elm_spinner_add(layout_mod->mod_data.base);
       elm_spinner_editable_set(field_obj, EINA_TRUE);
       elm_spinner_step_set(field_obj, 1);

       switch (field_type)
         {
            case ELM_DATETIME_YEAR:
              elm_spinner_wrap_set(field_obj, EINA_TRUE);
              elm_spinner_interval_set(field_obj, 0.1);
              break;

            case ELM_DATETIME_MONTH:
            case ELM_DATETIME_HOUR:
              elm_spinner_wrap_set(field_obj, EINA_TRUE);
              elm_spinner_interval_set(field_obj, 0.2);
              break;

            case ELM_DATETIME_DATE:
            case ELM_DATETIME_MINUTE:
              elm_spinner_wrap_set(field_obj, EINA_TRUE);
              elm_spinner_interval_set(field_obj, 0.1);
              break;

            default:
              ERR("the default case is not allowed");
              break;
         }

       evas_object_smart_callback_add(field_obj, "changed", _spinner_changed_cb, layout_mod);
       evas_object_smart_callback_add(field_obj, "entry,changed", _spinner_entry_changed_cb, layout_mod);
       evas_object_smart_callback_add(field_obj, "entry,show", _spinner_entry_show_cb, layout_mod);
       evas_object_smart_callback_add(field_obj, "entry,apply", _spinner_entry_apply_cb, layout_mod);
     }

   layout_mod->field_obj[field_type] = field_obj;
   evas_object_data_set(field_obj, "_field_type", (void *)field_type);

   _access_set(field_obj, field_type);

   return field_obj;
}

EAPI Elm_Datetime_Module_Data *
obj_hook(Evas_Object *obj)
{
   Input_Spinner_Module_Data *layout_mod;
   int idx;

   layout_mod = ELM_NEW(Input_Spinner_Module_Data);
   if (!layout_mod) return NULL;

   layout_mod->am_button = NULL;
   layout_mod->pm_button = NULL;

   for (idx = 0; idx < DATETIME_FIELD_COUNT; idx++)
     {
        layout_mod->field_obj[idx] = NULL;
        layout_mod->field_status[idx] = EINA_FALSE;
     }

   layout_mod->is_pm = EINA_FALSE;
   layout_mod->is_timepicker = EINA_FALSE;
   layout_mod->is_init = EINA_FALSE;
   layout_mod->is_month_changed = EINA_FALSE;
   layout_mod->pre_decimal_month = 0;
   layout_mod->pre_str_value = NULL;
   memset(layout_mod->user_locale, 0, DATETIME_LOCALE_LENGTH_MAX);

   evas_object_smart_callback_add(obj, "theme,changed", _widget_theme_changed_cb, layout_mod);
   evas_object_smart_callback_add(obj, "locale,changed", _locale_changed_cb, layout_mod);

   return (Elm_Datetime_Module_Data*)layout_mod;
}

EAPI void
obj_unhook(Elm_Datetime_Module_Data *module_data)
{
   Input_Spinner_Module_Data *layout_mod;

   layout_mod = (Input_Spinner_Module_Data *)module_data;
   if (!layout_mod) return;

   free(layout_mod);
   layout_mod = NULL;
}

EAPI void
obj_hide(Elm_Datetime_Module_Data *module_data EINA_UNUSED)
{
   return;
}

// module api funcs needed
EAPI int
elm_modapi_init(void *m EINA_UNUSED)
{
   return 1; // succeed always
}

EAPI int
elm_modapi_shutdown(void *m EINA_UNUSED)
{
   return 1; // succeed always
}
