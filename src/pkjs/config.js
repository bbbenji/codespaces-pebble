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
    type: "submit",
    defaultValue: "Save Settings"
  }
];