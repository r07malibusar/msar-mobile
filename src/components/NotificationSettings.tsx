import Checkbox from '@components/inputs/Checkbox';
import DropdownSelector from '@components/inputs/DropdownSelector';
import {
  getCriticalForChannel,
  getSoundForChannel,
  storeCriticalForChannel,
  storeSoundForChannel,
} from '@storage/mmkv';
import * as PushNotifications from '@utility/pushNotifications';
import { useEffect, useState } from 'react';

interface NotificationSettingsProps {
  title: string;
  channel: string;
  allowCritical?: boolean;
}

function NotificationSettings({
  title,
  channel,
  allowCritical = true,
}: NotificationSettingsProps) {
  const [sound, setSound] = useState('');
  const [critical, setCritical] = useState(false);

  useEffect(() => {
    async function getFromStorage() {
      setSound(await getSoundForChannel(channel) ?? '');
      setCritical(await getCriticalForChannel(channel) ?? false);
    }
    getFromStorage();
  }, [channel]);

  const onSoundSelect = async (item: any) => {
    const value = item.value;
    console.log(value);
    setSound(value);
    storeSoundForChannel(channel, value);
  };

  const onCheckToggle = (checked: boolean) => {
    setCritical(checked);
    storeCriticalForChannel(channel, checked);
  };

  const onButtonPress = async () => {
    PushNotifications.testDisplayNotification(channel);
  };

  return (
    <>
      <DropdownSelector
        title={title}
        options={PushNotifications.availableSounds}
        placeholder="Select a sound"
        selectedValue={sound}
        onSelect={onSoundSelect}
        onRightPress={onButtonPress}
        rightButton={require('@assets/icons/frequency.png')}
      />
      {allowCritical && (
        <Checkbox
          title="Critical Alert"
          checked={critical}
          onToggle={onCheckToggle}
        />
      )}
    </>
  );
}

export default NotificationSettings;
