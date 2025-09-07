module.exports = [
  {
    type: "heading",
    defaultValue: "SMPL Configuration"
  },
  {
    type: "text",
    defaultValue: "Configure your SMPL watchface fonts."
  },
  {
    type: "section",
    items: [
      {
        type: "heading",
        defaultValue: "Font Settings"
      },
      {
        type: "select",
        messageKey: "HoursFont",
        defaultValue: 0,
        label: "Hours Font",
        description: "Choose font weight for the hours display",
        options: [
          { 
            label: "Light", 
            value: 0 
          },
          { 
            label: "Regular", 
            value: 1 
          },
          { 
            label: "Bold", 
            value: 2 
          }
        ]
      },
      {
        type: "select",
        messageKey: "MinutesFont",
        defaultValue: 1,
        label: "Minutes Font",
        description: "Choose font weight for the minutes display",
        options: [
          { 
            label: "Light", 
            value: 0 
          },
          { 
            label: "Regular", 
            value: 1 
          },
          { 
            label: "Bold", 
            value: 2 
          }
        ]
      }
    ]
  },
  {
    type: "section",
    items: [
      {
        type: "heading",
        defaultValue: "Widget Settings"
      },
      {
        type: "select",
        messageKey: "LeftWidget",
        defaultValue: 0,
        label: "Left Widget",
        description: "Choose what to display on the left side of the clock",
        options: [
          { 
            label: "None", 
            value: 0 
          },
          { 
            label: "Temperature", 
            value: 1 
          },
          { 
            label: "Date", 
            value: 2 
          },
          { 
            label: "Battery", 
            value: 3 
          }
        ]
      },
      {
        type: "select",
        messageKey: "RightWidget",
        defaultValue: 0,
        label: "Right Widget",
        description: "Choose what to display on the right side of the clock",
        options: [
          { 
            label: "None", 
            value: 0 
          },
          { 
            label: "Temperature", 
            value: 1 
          },
          { 
            label: "Date", 
            value: 2 
          },
          { 
            label: "Battery", 
            value: 3 
          }
        ]
      }
    ]
  },
  {
    type: "submit",
    defaultValue: "Save Settings"
  }
];