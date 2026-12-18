// unstable
#define DWG_TYPE DWG_TYPE_ACMECOMMANDHISTORY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL num_commands;
  Dwg_ACMECOMMANDHISTORY_Command *commands;

  dwg_obj_acmecommandhistory *_obj = dwg_object_to_ACMECOMMANDHISTORY (obj);

  CHK_ENTITY_TYPE (_obj, ACMECOMMANDHISTORY, num_commands, BL);
  if (!dwg_dynapi_entity_value (_obj, "ACMECOMMANDHISTORY", "commands",
                                &commands, NULL))
    fail ("ACMECOMMANDHISTORY.commands");
  if (num_commands && !commands)
    fail ("ACMECOMMANDHISTORY.commands NULL");
  for (unsigned i = 0; i < num_commands; i++)
    {
      CHK_SUBCLASS_TYPE (commands[i], ACMECOMMANDHISTORY_Command, has_name,
                         RC);
      if (commands[i].has_name)
        {
          CHK_SUBCLASS_UTF8TEXT (commands[i], ACMECOMMANDHISTORY_Command,
                                 name);
        }
      CHK_SUBCLASS_TYPE (commands[i], ACMECOMMANDHISTORY_Command, num_args,
                         BL);
      if (commands[i].num_args && !commands[i].args)
        fail ("ACMECOMMANDHISTORY.commands[%u].args NULL", i);
      for (unsigned j = 0; j < commands[i].num_args; j++)
        {
          CHK_SUBCLASS_TYPE (commands[i].args[j], ACMECOMMANDHISTORY_Arg,
                             has_value, RC);
          if (commands[i].args[j].has_value)
            {
              CHK_SUBCLASS_UTF8TEXT (commands[i].args[j],
                                     ACMECOMMANDHISTORY_Arg, value);
            }
        }
    }
}
